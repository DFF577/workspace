#include "rglzycszthandler.h"

#include <ctkServiceReference.h>
#include <service/event/ctkEventAdmin.h>
#include <service/event/ctkEventConstants.h>
#include <iostream>
// 判断 T 是否有 jyh 成员
template <typename T, typename = void>
struct has_jyh_member : std::false_type {};

template <typename T>
struct has_jyh_member<T, std::void_t<decltype(std::declval<T>().jyh)>> : std::true_type {};

template <typename T, typename Value>
void assignTest(T& obj, Value value) {
    if constexpr (has_jyh_member<T>::value){
        obj.jyh = value;
    }
    else
        std::cout << "No 'jyh' member found." << std::endl;
}


rglzycsztHandler::rglzycsztHandler(ctkPluginContext *context, QObject *parent) :
    QObject(parent),
    m_context(context)
{
    ctkServiceReference ref = context->getServiceReference("ExtensionSystem::IEventAdmin");
    if (ref)
    {
        m_eventAdmin = qobject_cast<ExtensionSystem::IEventAdmin *>(context->getService(ref));
        if(m_eventAdmin == nullptr)
            return;
    }

    ctkServiceReference refLog = context->getServiceReference("ILog::ILogManager");
    if (ref)
    {
        m_logAdmin = qobject_cast<ILog::ILogManager *>(context->getService(refLog));
        if(m_logAdmin == nullptr)
            return;
    }


    //A109,B09/3F47_sender 这个是流程控制插件发送过来赋值的，RXTopics::RecvCommadAll_network这个是接收通信插件发送来的其他分系统上报的
    QString pzxbs = "A109,B09";
    QStringList pzxbsList = pzxbs.split(",",QString::SkipEmptyParts);
    for(int i = 0; i < pzxbsList.size(); ++i)
    {
        if(i == 0)
        {
            m_mainPzx = pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/3F47_sender", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/3F47_reporter", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/3F47_resulter", this);

            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(m_mainPzx).arg("3F47"), this);
            m_senderPzxbs = pzxbsList.at(i)+"/3F47_sender";
            m_reporterPzxbs = pzxbsList.at(i)+"/3F47_reporter";
            m_resulterPzxbs = pzxbsList.at(i)+"/3F47_resulter";
        }
        else
        {
            m_recvierPzxbs << pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(pzxbsList.at(i)).arg("3F47"), this);
        }
    }
}

rglzycsztHandler::~rglzycsztHandler()
{

}

void rglzycsztHandler::handleEvent(const MsgData &event)
{
    //当前处理在线程中
    if(event.topic() == m_reporterPzxbs)
    {
        librglzycszt::Response response;


        librglzycszt::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        librglzycszt::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        librglzycszt::rglzycsztSender sender;
        sender.m_response = response;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(librglzycszt::CommandResponse, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(librglzycszt::CommandResponse, head, tail, big_endian);

        QByteArray byteArray(sendData.data(), sendData.size());
        int ctype = event.data("ctype").toInt();



        MsgData paramChangeEvent(RXTopics::SendCommadAll_network, QString());
        paramChangeEvent.setData("data", byteArray);
        if(ctype == 0 || ctype == 1)
        {
            QString sendIp = event.data("sendip").toString();
            int sendPort = event.data("sendport").toInt();
            paramChangeEvent.setData("ctype", ctype);
            paramChangeEvent.setData("sendip", sendIp);
            paramChangeEvent.setData("sendport", sendPort);
        }
        else if(ctype == 2)
        {
            paramChangeEvent.setData("ctype", ctype);
            paramChangeEvent.setData("rid_422", event.data(QString("rid_422")));

        }
        bool ok;
        paramChangeEvent.setData("sid", event.data(QString("sid")).toString().toLongLong(&ok, 16));
        paramChangeEvent.setData("rid", event.data(QString("rid")).toString().toLongLong(&ok, 16));
        paramChangeEvent.setData("cmdcode", event.data(QString("cmdcode")));
        paramChangeEvent.setData("cmdname", event.data(QString("cmdname")));

        if(m_eventAdmin)
            m_eventAdmin->postEvent(paramChangeEvent);

    }
    else if(event.topic() == m_resulterPzxbs)
    {
        librglzycszt::Result result;


        librglzycszt::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        librglzycszt::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        librglzycszt::rglzycsztSender sender;
        sender.m_result = result;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(librglzycszt::CommandResult, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(librglzycszt::CommandResult, head, tail, big_endian);

        QByteArray byteArray(sendData.data(), sendData.size());
        int ctype = event.data("ctype").toInt();



        MsgData paramChangeEvent(RXTopics::SendCommadAll_network, QString());
        paramChangeEvent.setData("data", byteArray);
        if(ctype == 0 || ctype == 1)
        {
            QString sendIp = event.data("sendip").toString();
            int sendPort = event.data("sendport").toInt();
            paramChangeEvent.setData("ctype", ctype);
            paramChangeEvent.setData("sendip", sendIp);
            paramChangeEvent.setData("sendport", sendPort);
        }
        else if(ctype == 2)
        {
            paramChangeEvent.setData("ctype", ctype);
            paramChangeEvent.setData("rid_422", event.data(QString("rid_422")));

        }
        bool ok;
        paramChangeEvent.setData("sid", event.data(QString("sid")).toString().toLongLong(&ok, 16));
        paramChangeEvent.setData("rid", event.data(QString("rid")).toString().toLongLong(&ok, 16));
        paramChangeEvent.setData("cmdcode", event.data(QString("cmdcode")));
        paramChangeEvent.setData("cmdname", event.data(QString("cmdname")));

        if(m_eventAdmin)
            m_eventAdmin->postEvent(paramChangeEvent);

    }
    else if(event.topic() == m_senderPzxbs)//作为发送者，发送指令,流程控制插件进行赋值
    {
        librglzycszt::Request request;
        request.id1779263077174 = event.data(QString("id1779263077174")).toString().toULongLong();
        request.id1779263077319 = event.data(QString("id1779263077319")).toString().toInt();
        request.id1779263077454.id1779263269462 = event.data(QString("id1779263269462")).toString().toULongLong();
        request.id1779263077454.id1779263269615 = event.data(QString("id1779263269615")).toString().toULongLong();
        request.id1779263077454.id1779263269767 = event.data(QString("id1779263269767")).toString().toULongLong();
        request.id1779263077454.id1779263270206 = event.data(QString("id1779263270206")).toString().toULongLong();
        request.id1779263077454.id1779263270495 = event.data(QString("id1779263270495")).toString().toULongLong();
        request.id1779263077454.id1779263270744 = event.data(QString("id1779263270744")).toString().toULongLong();
        request.id1779263077598.id1779263369910 = event.data(QString("id1779263369910")).toString().toULongLong();
        request.id1779263077598.id1779263370162 = event.data(QString("id1779263370162")).toString().toULongLong();
        request.id1779263077598.id1779263370495 = event.data(QString("id1779263370495")).toString().toULongLong();
        request.id1779263077598.id1779263370814 = event.data(QString("id1779263370814")).toString().toULongLong();
        request.id1779263077598.id1779263371190 = event.data(QString("id1779263371190")).toString().toULongLong();
        request.id1779263077598.id1779263371582 = event.data(QString("id1779263371582")).toString().toULongLong();
        request.id1779263518334.id1779263663575 = event.data(QString("id1779263663575")).toString().toUInt();
        request.id1779263518334.id1779263682567 = event.data(QString("id1779263682567")).toString().toUInt();
        request.id1779263518334.id1779263682862 = event.data(QString("id1779263682862")).toString().toUInt();
        request.id1779263518334.id1779263683222 = event.data(QString("id1779263683222")).toString().toUInt();
        request.id1779263517375.id1779263664471 = event.data(QString("id1779263664471")).toString().toUInt();
        request.id1779263517375.id1779263841150 = event.data(QString("id1779263841150")).toString().toUInt();
        request.id1779263517375.id1779263841447 = event.data(QString("id1779263841447")).toString().toUInt();
        request.id1779263517375.id1779263843871 = event.data(QString("id1779263843871")).toString().toUInt();
        request.id1779263516958.id1779263665831 = event.data(QString("id1779263665831")).toString().toUInt();
        request.id1779263516958.id1779263924719 = event.data(QString("id1779263924719")).toString().toUInt();
        request.id1779263516958.id1779263925040 = event.data(QString("id1779263925040")).toString().toUInt();
        request.id1779263516958.id1779263925374 = event.data(QString("id1779263925374")).toString().toUInt();
        request.id1779263516958.id1779263926759 = event.data(QString("id1779263926759")).toString().toUInt();
        request.id1779263516958.id1779263927014 = event.data(QString("id1779263927014")).toString().toUInt();
        request.id1779263516958.id1779263927271 = event.data(QString("id1779263927271")).toString().toUInt();
        request.id1779263516958.id1779263927599 = event.data(QString("id1779263927599")).toString().toUInt();
        request.id1779263516478.id1779263666647 = event.data(QString("id1779263666647")).toString().toUInt();
        request.id1779263516478.id1779263979976 = event.data(QString("id1779263979976")).toString().toUInt();
        request.id1779263516478.id1779263980359 = event.data(QString("id1779263980359")).toString().toUInt();
        request.id1779263516478.id1779263980695 = event.data(QString("id1779263980695")).toString().toUInt();
        request.id1779263516478.id1779263981086 = event.data(QString("id1779263981086")).toString().toUInt();
        request.id1779263516478.id1779263982918 = event.data(QString("id1779263982918")).toString().toUInt();
        request.id1779263516478.id1779263983102 = event.data(QString("id1779263983102")).toString().toUInt();
        request.id1779263516478.id1779263983286 = event.data(QString("id1779263983286")).toString().toUInt();
        request.id1779263077886.id1779264305479 = event.data(QString("id1779264305479")).toString().toUInt();
        request.id1779263077886.id1779264305650 = event.data(QString("id1779264305650")).toString().toUInt();
        request.id1779263077886.id1779264305807 = event.data(QString("id1779264305807")).toString().toUInt();
        request.id1779263077886.id1779264306095 = event.data(QString("id1779264306095")).toString().toUInt();
        request.id1779263078030.id1779264434584 = event.data(QString("id1779264434584")).toString().toUInt();
        request.id1779263078030.id1779264435207 = event.data(QString("id1779264435207")).toString().toUInt();
        request.id1779263078030.id1779264435607 = event.data(QString("id1779264435607")).toString().toUInt();
        request.id1779263078030.id1779417741403 = event.data(QString("id1779417741403")).toString().toUInt();
        request.id1779263078174.id1779264616839 = event.data(QString("id1779264616839")).toString().toUInt();
        request.id1779263078174.id1779264617951 = event.data(QString("id1779264617951")).toString().toUInt();
        request.id1779263078174.id1779264618223 = event.data(QString("id1779264618223")).toString().toUInt();
        request.id1779263078174.id1779264618535 = event.data(QString("id1779264618535")).toString().toUInt();
        request.id1779263078327.id1779264723959 = event.data(QString("id1779264723959")).toString().toUInt();
        request.id1779263078327.id1779264724225 = event.data(QString("id1779264724225")).toString().toUInt();
        request.id1779263078327.id1779264724439 = event.data(QString("id1779264724439")).toString().toUInt();
        request.id1779263078327.id1779264724799 = event.data(QString("id1779264724799")).toString().toUInt();
        request.id1779263078478.id1779264821264 = event.data(QString("id1779264821264")).toString().toUInt();
        request.id1779263078478.id1779264821537 = event.data(QString("id1779264821537")).toString().toUInt();
        request.id1779263078478.id1779264821824 = event.data(QString("id1779264821824")).toString().toUInt();
        request.id1779263078478.id1779264822127 = event.data(QString("id1779264822127")).toString().toUInt();
        request.id1779263078622.id1779264955423 = event.data(QString("id1779264955423")).toString().toUInt();
        request.id1779263078622.id1779264955697 = event.data(QString("id1779264955697")).toString().toUInt();
        request.id1779263078622.id1779264955992 = event.data(QString("id1779264955992")).toString().toUInt();
        request.id1779263078622.id1779264956319 = event.data(QString("id1779264956319")).toString().toUInt();
        request.id1779263078766.id1779265102199 = event.data(QString("id1779265102199")).toString().toUInt();
        request.id1779263078766.id1779265102395 = event.data(QString("id1779265102395")).toString().toUInt();
        request.id1779263078766.id1779265102592 = event.data(QString("id1779265102592")).toString().toUInt();
        request.id1779263078766.id1779265102855 = event.data(QString("id1779265102855")).toString().toUInt();
        request.id1779263078918.id1779265104791 = event.data(QString("id1779265104791")).toString().toUInt();
        request.id1779263078918.id1779265104956 = event.data(QString("id1779265104956")).toString().toUInt();
        request.id1779263078918.id1779265105119 = event.data(QString("id1779265105119")).toString().toUInt();
        request.id1779263078918.id1779265105423 = event.data(QString("id1779265105423")).toString().toUInt();
        request.id1779263079070.id1779265347960 = event.data(QString("id1779265347960")).toString().toLongLong();
        request.id1779263079070.id1779265348424 = event.data(QString("id1779265348424")).toString().toLongLong();
        request.id1779263079070.id1779265352096 = event.data(QString("id1779265352096")).toString().toLongLong();
        request.id1779263079070.id1779265352303 = event.data(QString("id1779265352303")).toString().toLongLong();
        request.id1779263079222.id1779265486352 = event.data(QString("id1779265486352")).toString().toLongLong();
        request.id1779263079222.id1779265486533 = event.data(QString("id1779265486533")).toString().toLongLong();
        request.id1779263079222.id1779265486735 = event.data(QString("id1779265486735")).toString().toLongLong();
        request.id1779263079222.id1779265487024 = event.data(QString("id1779265487024")).toString().toLongLong();
        request.id1779266220953 = event.data(QString("id1779266220953")).toString().toInt();
        request.id1779266228000 = event.data(QString("id1779266228000")).toString().toInt();
        request.id1779266227848 = event.data(QString("id1779266227848")).toString().toInt();
        request.id1779266227704 = event.data(QString("id1779266227704")).toString().toInt();
        request.id1779266227545 = event.data(QString("id1779266227545")).toString().toInt();
        request.id1779266227391 = event.data(QString("id1779266227391")).toString().toInt();
        request.id1779266227240 = event.data(QString("id1779266227240")).toString().toInt();
        request.id1779266227088 = event.data(QString("id1779266227088")).toString().toInt();
        request.id1779266226945 = event.data(QString("id1779266226945")).toString().toInt();
        request.id1779266226768 = event.data(QString("id1779266226768")).toString().toInt();
        request.id1779266226536 = event.data(QString("id1779266226536")).toString().toInt();
        request.id1779266224728 = event.data(QString("id1779266224728")).toString().toInt();
        request.id1779266224368 = event.data(QString("id1779266224368")).toString().toInt();
        request.id1779266223913 = event.data(QString("id1779266223913")).toString().toInt();
        request.id1779266223464 = event.data(QString("id1779266223464")).toString().toInt();
        request.id1779266307081 = event.data(QString("id1779266307081")).toString().toInt();
        request.id1779266306783 = event.data(QString("id1779266306783")).toString().toInt();
        request.id1779266325336 = event.data(QString("id1779266325336")).toString().toInt();
        request.id1779266324880 = event.data(QString("id1779266324880")).toString().toInt();
        request.id1779266223032 = event.data(QString("id1779266223032")).toString().toInt();
        

        for(int i = 0; i < event.data(QString("id1779263079518")).toString().toULongLong(); ++i) {
            librglzycszt::Id1779263079518 array_1;
            array_1.id1779266489464 = event.data(QString("id1779266489464_%1").arg(i+1)).toString().toUInt();
            array_1.id1779266489840 = event.data(QString("id1779266489840_%1").arg(i+1)).toString().toInt();
            array_1.id1779266490104 = event.data(QString("id1779266490104_%1").arg(i+1)).toString().toInt();
            array_1.id1779266490440 = event.data(QString("id1779266490440_%1").arg(i+1)).toString().toUInt();
            array_1.id1779266495104 = event.data(QString("id1779266495104_%1").arg(i+1)).toString().toInt();
            array_1.id1779266495354 = event.data(QString("id1779266495354_%1").arg(i+1)).toString().toInt();
            array_1.id1779266540700 = event.data(QString("id1779266540700_%1").arg(i+1)).toString().toInt();
            array_1.id1779266540968 = event.data(QString("id1779266540968_%1").arg(i+1)).toString().toInt();
            array_1.id1779266541273 = event.data(QString("id1779266541273_%1").arg(i+1)).toString().toUInt();
            array_1.id1779266541832 = event.data(QString("id1779266541832_%1").arg(i+1)).toString().toUInt();
            array_1.id1779266561868 = event.data(QString("id1779266561868_%1").arg(i+1)).toString().toUInt();
            request.id1779263079518.push_back(array_1);
        }

        request.id1779267569340.id1779267586921 = event.data(QString("id1779267586921")).toString().toUInt();
        request.id1779267569340.id1779267589152 = event.data(QString("id1779267589152")).toString().toUInt();
        request.id1779267569340.id1779267589769 = event.data(QString("id1779267589769")).toString().toUInt();
        request.id1779267569340.id1779267613865 = event.data(QString("id1779267613865")).toString().toUInt();
        request.id1779267569340.id1779267614249 = event.data(QString("id1779267614249")).toString().toUInt();
        request.id1779267569340.id1779267614529 = event.data(QString("id1779267614529")).toString().toUInt();
        request.id1779267569340.id1779267614697 = event.data(QString("id1779267614697")).toString().toUInt();
        request.id1779267569340.id1779267614857 = event.data(QString("id1779267614857")).toString().toUInt();
        request.id1779267569340.id1779267642625 = event.data(QString("id1779267642625")).toString().toUInt();
        request.id1779267569340.id1779267643113 = event.data(QString("id1779267643113")).toString().toUInt();
        request.id1779267569340.id1779267643637 = event.data(QString("id1779267643637")).toString().toUInt();
        request.id1779267569340.id1779267643841 = event.data(QString("id1779267643841")).toString().toUInt();
        request.id1779267569340.id1779267644281 = event.data(QString("id1779267644281")).toString().toUInt();
        request.id1779267569340.id1779267647065 = event.data(QString("id1779267647065")).toString().toUInt();
        request.id1779267569340.id1779267647408 = event.data(QString("id1779267647408")).toString().toUInt();
        request.id1779267569340.id1779267692008 = event.data(QString("id1779267692008")).toString().toUInt();
        strcpy(request.id1779267804734, event.data(QString("id1779267804734")).toString().toLocal8Bit().constData());
        request.id1779267926003.id1779267946561 = event.data(QString("id1779267946561")).toString().toUInt();
        request.id1779267926003.id1779267946993 = event.data(QString("id1779267946993")).toString().toUInt();
        request.id1779267926003.id1779267947681 = event.data(QString("id1779267947681")).toString().toUInt();
        request.id1779267926003.id1779267947881 = event.data(QString("id1779267947881")).toString().toUInt();
        request.id1779267926003.id1779267948057 = event.data(QString("id1779267948057")).toString().toUInt();
        request.id1779267926003.id1779267948233 = event.data(QString("id1779267948233")).toString().toUInt();
        request.id1779267926003.id1779267948489 = event.data(QString("id1779267948489")).toString().toUInt();
        request.id1779267926003.id1779267948709 = event.data(QString("id1779267948709")).toString().toUInt();
        request.id1779267926003.id1779267948969 = event.data(QString("id1779267948969")).toString().toUInt();
        request.id1779267926003.id1779267949313 = event.data(QString("id1779267949313")).toString().toUInt();
        request.id1779267926003.id1779267950161 = event.data(QString("id1779267950161")).toString().toUInt();
        request.id1779267926003.id1779267950409 = event.data(QString("id1779267950409")).toString().toUInt();
        request.id1779267926003.id1779267950721 = event.data(QString("id1779267950721")).toString().toUInt();
        request.id1779267926003.id1779267951186 = event.data(QString("id1779267951186")).toString().toUInt();
        request.id1779267926003.id1779267951713 = event.data(QString("id1779267951713")).toString().toUInt();
        request.id1779267926003.id1779267952153 = event.data(QString("id1779267952153")).toString().toUInt();
        strcpy(request.id1779268521905, event.data(QString("id1779268521905")).toString().toLocal8Bit().constData());
        

        for(int i = 0; i < event.data(QString("id1779268222537")).toString().toULongLong(); ++i) {
            librglzycszt::Id1779268222537 array_1;
            array_1.id1779268356274 = event.data(QString("id1779268356274_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268356467 = event.data(QString("id1779268356467_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268356761 = event.data(QString("id1779268356761_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268357145 = event.data(QString("id1779268357145_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268357489 = event.data(QString("id1779268357489_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268357713 = event.data(QString("id1779268357713_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268357905 = event.data(QString("id1779268357905_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268358129 = event.data(QString("id1779268358129_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268358322 = event.data(QString("id1779268358322_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268358554 = event.data(QString("id1779268358554_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268358769 = event.data(QString("id1779268358769_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268358961 = event.data(QString("id1779268358961_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268359233 = event.data(QString("id1779268359233_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268359497 = event.data(QString("id1779268359497_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268359665 = event.data(QString("id1779268359665_%1").arg(i+1)).toString().toUInt();
            array_1.id1779268413865 = event.data(QString("id1779268413865_%1").arg(i+1)).toString().toUInt();
            request.id1779268222537.push_back(array_1);
        }



        librglzycszt::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        librglzycszt::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        librglzycszt::rglzycsztSender sender;
        sender.m_request = request;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(librglzycszt::CommandRequest, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(librglzycszt::CommandRequest, head, tail, big_endian);

        QByteArray byteArray(sendData.data(), sendData.size());
        int ctype = event.data("ctype").toInt();



        MsgData paramChangeEvent(RXTopics::SendCommadAll_network, QString());
        paramChangeEvent.setData("data", byteArray);
        if(ctype == 0 || ctype == 1)
        {
            QString sendIp = event.data("sendip").toString();
            int sendPort = event.data("sendport").toInt();
            paramChangeEvent.setData("ctype", ctype);
            paramChangeEvent.setData("sendip", sendIp);
            paramChangeEvent.setData("sendport", sendPort);
        }
        else if(ctype == 2)
        {
            paramChangeEvent.setData("ctype", ctype);
            paramChangeEvent.setData("rid_422", event.data(QString("rid_422")));

        }
        bool ok;
        paramChangeEvent.setData("sid", event.data(QString("sid")).toString().toLongLong(&ok, 16));
        paramChangeEvent.setData("rid", event.data(QString("rid")).toString().toLongLong(&ok, 16));
        paramChangeEvent.setData("cmdcode", event.data(QString("cmdcode")));
        paramChangeEvent.setData("cmdname", event.data(QString("cmdname")));

        if(m_eventAdmin)
            m_eventAdmin->postEvent(paramChangeEvent);
    }
    else if(event.topic() == QString("rx/network/recvallcommd/%1/3F47").arg(m_mainPzx)) //发送者的数据
    {
        //需要先读取头的isack，看是上报，还是响应
        QByteArray array = event.data("data").toByteArray();
        librglzycszt::rglzycsztSender sender;
        librglzycszt::Head head;
        librglzycszt::Tail tail;

        int64_t isack = event.data("head_isack").toLongLong();
        int64_t ack = event.data("head_ack").toLongLong();
        int64_t head_rid = event.data("head_rid").toLongLong();

        int64_t head_sid = event.data("head_sid").toLongLong();
        QString sid_str = QString::number(head_sid, 16).toUpper();
        sender.unpack(librglzycszt::CommandRequest, head, tail, array.data(), array.size(), m_big_endian_jx);            //打包成qvariatmap发布，这里需要代码生成

        if(isack == 0)
        {
            QString topic = "datapool/"  + sid_str + "/" + "3F47";
            MsgData dataFlowEvent(topic, QString());
            //TODO  py增加类型CommandRequest的帧体读取

        /////////////////////////////////////////////////////////////////////////
        // head数据流
        dataFlowEvent.setData(QString("id17788240028040"), head.id17788240028040);
        dataFlowEvent.setData(QString("id17788240028041"), head.id17788240028041);
        dataFlowEvent.setData(QString("sid"), head.sid);
        dataFlowEvent.setData(QString("rid"), head.rid);
        dataFlowEvent.setData(QString("num"), head.num);
        dataFlowEvent.setData(QString("rand"), head.rand);
        dataFlowEvent.setData(QString("cmdcode"), head.cmdcode);
        dataFlowEvent.setData(QString("ack"), head.ack);
        dataFlowEvent.setData(QString("isack"), head.isack);

        // body数据流
        dataFlowEvent.setData(QString("id1779263077174"), sender.m_request.id1779263077174);
        dataFlowEvent.setData(QString("id1779263077319"), sender.m_request.id1779263077319);
        dataFlowEvent.setData(QString("id1779263269462"), sender.m_request.id1779263077454.id1779263269462);
        dataFlowEvent.setData(QString("id1779263269615"), sender.m_request.id1779263077454.id1779263269615);
        dataFlowEvent.setData(QString("id1779263269767"), sender.m_request.id1779263077454.id1779263269767);
        dataFlowEvent.setData(QString("id1779263270206"), sender.m_request.id1779263077454.id1779263270206);
        dataFlowEvent.setData(QString("id1779263270495"), sender.m_request.id1779263077454.id1779263270495);
        dataFlowEvent.setData(QString("id1779263270744"), sender.m_request.id1779263077454.id1779263270744);
        dataFlowEvent.setData(QString("id1779263369910"), sender.m_request.id1779263077598.id1779263369910);
        dataFlowEvent.setData(QString("id1779263370162"), sender.m_request.id1779263077598.id1779263370162);
        dataFlowEvent.setData(QString("id1779263370495"), sender.m_request.id1779263077598.id1779263370495);
        dataFlowEvent.setData(QString("id1779263370814"), sender.m_request.id1779263077598.id1779263370814);
        dataFlowEvent.setData(QString("id1779263371190"), sender.m_request.id1779263077598.id1779263371190);
        dataFlowEvent.setData(QString("id1779263371582"), sender.m_request.id1779263077598.id1779263371582);
        dataFlowEvent.setData(QString("id1779263663575"), sender.m_request.id1779263518334.id1779263663575);
        dataFlowEvent.setData(QString("id1779263682567"), sender.m_request.id1779263518334.id1779263682567);
        dataFlowEvent.setData(QString("id1779263682862"), sender.m_request.id1779263518334.id1779263682862);
        dataFlowEvent.setData(QString("id1779263683222"), sender.m_request.id1779263518334.id1779263683222);
        dataFlowEvent.setData(QString("id1779263664471"), sender.m_request.id1779263517375.id1779263664471);
        dataFlowEvent.setData(QString("id1779263841150"), sender.m_request.id1779263517375.id1779263841150);
        dataFlowEvent.setData(QString("id1779263841447"), sender.m_request.id1779263517375.id1779263841447);
        dataFlowEvent.setData(QString("id1779263843871"), sender.m_request.id1779263517375.id1779263843871);
        dataFlowEvent.setData(QString("id1779263665831"), sender.m_request.id1779263516958.id1779263665831);
        dataFlowEvent.setData(QString("id1779263924719"), sender.m_request.id1779263516958.id1779263924719);
        dataFlowEvent.setData(QString("id1779263925040"), sender.m_request.id1779263516958.id1779263925040);
        dataFlowEvent.setData(QString("id1779263925374"), sender.m_request.id1779263516958.id1779263925374);
        dataFlowEvent.setData(QString("id1779263926759"), sender.m_request.id1779263516958.id1779263926759);
        dataFlowEvent.setData(QString("id1779263927014"), sender.m_request.id1779263516958.id1779263927014);
        dataFlowEvent.setData(QString("id1779263927271"), sender.m_request.id1779263516958.id1779263927271);
        dataFlowEvent.setData(QString("id1779263927599"), sender.m_request.id1779263516958.id1779263927599);
        dataFlowEvent.setData(QString("id1779263666647"), sender.m_request.id1779263516478.id1779263666647);
        dataFlowEvent.setData(QString("id1779263979976"), sender.m_request.id1779263516478.id1779263979976);
        dataFlowEvent.setData(QString("id1779263980359"), sender.m_request.id1779263516478.id1779263980359);
        dataFlowEvent.setData(QString("id1779263980695"), sender.m_request.id1779263516478.id1779263980695);
        dataFlowEvent.setData(QString("id1779263981086"), sender.m_request.id1779263516478.id1779263981086);
        dataFlowEvent.setData(QString("id1779263982918"), sender.m_request.id1779263516478.id1779263982918);
        dataFlowEvent.setData(QString("id1779263983102"), sender.m_request.id1779263516478.id1779263983102);
        dataFlowEvent.setData(QString("id1779263983286"), sender.m_request.id1779263516478.id1779263983286);
        dataFlowEvent.setData(QString("id1779264305479"), sender.m_request.id1779263077886.id1779264305479);
        dataFlowEvent.setData(QString("id1779264305650"), sender.m_request.id1779263077886.id1779264305650);
        dataFlowEvent.setData(QString("id1779264305807"), sender.m_request.id1779263077886.id1779264305807);
        dataFlowEvent.setData(QString("id1779264306095"), sender.m_request.id1779263077886.id1779264306095);
        dataFlowEvent.setData(QString("id1779264434584"), sender.m_request.id1779263078030.id1779264434584);
        dataFlowEvent.setData(QString("id1779264435207"), sender.m_request.id1779263078030.id1779264435207);
        dataFlowEvent.setData(QString("id1779264435607"), sender.m_request.id1779263078030.id1779264435607);
        dataFlowEvent.setData(QString("id1779417741403"), sender.m_request.id1779263078030.id1779417741403);
        dataFlowEvent.setData(QString("id1779264616839"), sender.m_request.id1779263078174.id1779264616839);
        dataFlowEvent.setData(QString("id1779264617951"), sender.m_request.id1779263078174.id1779264617951);
        dataFlowEvent.setData(QString("id1779264618223"), sender.m_request.id1779263078174.id1779264618223);
        dataFlowEvent.setData(QString("id1779264618535"), sender.m_request.id1779263078174.id1779264618535);
        dataFlowEvent.setData(QString("id1779264723959"), sender.m_request.id1779263078327.id1779264723959);
        dataFlowEvent.setData(QString("id1779264724225"), sender.m_request.id1779263078327.id1779264724225);
        dataFlowEvent.setData(QString("id1779264724439"), sender.m_request.id1779263078327.id1779264724439);
        dataFlowEvent.setData(QString("id1779264724799"), sender.m_request.id1779263078327.id1779264724799);
        dataFlowEvent.setData(QString("id1779264821264"), sender.m_request.id1779263078478.id1779264821264);
        dataFlowEvent.setData(QString("id1779264821537"), sender.m_request.id1779263078478.id1779264821537);
        dataFlowEvent.setData(QString("id1779264821824"), sender.m_request.id1779263078478.id1779264821824);
        dataFlowEvent.setData(QString("id1779264822127"), sender.m_request.id1779263078478.id1779264822127);
        dataFlowEvent.setData(QString("id1779264955423"), sender.m_request.id1779263078622.id1779264955423);
        dataFlowEvent.setData(QString("id1779264955697"), sender.m_request.id1779263078622.id1779264955697);
        dataFlowEvent.setData(QString("id1779264955992"), sender.m_request.id1779263078622.id1779264955992);
        dataFlowEvent.setData(QString("id1779264956319"), sender.m_request.id1779263078622.id1779264956319);
        dataFlowEvent.setData(QString("id1779265102199"), sender.m_request.id1779263078766.id1779265102199);
        dataFlowEvent.setData(QString("id1779265102395"), sender.m_request.id1779263078766.id1779265102395);
        dataFlowEvent.setData(QString("id1779265102592"), sender.m_request.id1779263078766.id1779265102592);
        dataFlowEvent.setData(QString("id1779265102855"), sender.m_request.id1779263078766.id1779265102855);
        dataFlowEvent.setData(QString("id1779265104791"), sender.m_request.id1779263078918.id1779265104791);
        dataFlowEvent.setData(QString("id1779265104956"), sender.m_request.id1779263078918.id1779265104956);
        dataFlowEvent.setData(QString("id1779265105119"), sender.m_request.id1779263078918.id1779265105119);
        dataFlowEvent.setData(QString("id1779265105423"), sender.m_request.id1779263078918.id1779265105423);
        dataFlowEvent.setData(QString("id1779265347960"), sender.m_request.id1779263079070.id1779265347960);
        dataFlowEvent.setData(QString("id1779265348424"), sender.m_request.id1779263079070.id1779265348424);
        dataFlowEvent.setData(QString("id1779265352096"), sender.m_request.id1779263079070.id1779265352096);
        dataFlowEvent.setData(QString("id1779265352303"), sender.m_request.id1779263079070.id1779265352303);
        dataFlowEvent.setData(QString("id1779265486352"), sender.m_request.id1779263079222.id1779265486352);
        dataFlowEvent.setData(QString("id1779265486533"), sender.m_request.id1779263079222.id1779265486533);
        dataFlowEvent.setData(QString("id1779265486735"), sender.m_request.id1779263079222.id1779265486735);
        dataFlowEvent.setData(QString("id1779265487024"), sender.m_request.id1779263079222.id1779265487024);
        dataFlowEvent.setData(QString("id1779266220953"), sender.m_request.id1779266220953);
        dataFlowEvent.setData(QString("id1779266228000"), sender.m_request.id1779266228000);
        dataFlowEvent.setData(QString("id1779266227848"), sender.m_request.id1779266227848);
        dataFlowEvent.setData(QString("id1779266227704"), sender.m_request.id1779266227704);
        dataFlowEvent.setData(QString("id1779266227545"), sender.m_request.id1779266227545);
        dataFlowEvent.setData(QString("id1779266227391"), sender.m_request.id1779266227391);
        dataFlowEvent.setData(QString("id1779266227240"), sender.m_request.id1779266227240);
        dataFlowEvent.setData(QString("id1779266227088"), sender.m_request.id1779266227088);
        dataFlowEvent.setData(QString("id1779266226945"), sender.m_request.id1779266226945);
        dataFlowEvent.setData(QString("id1779266226768"), sender.m_request.id1779266226768);
        dataFlowEvent.setData(QString("id1779266226536"), sender.m_request.id1779266226536);
        dataFlowEvent.setData(QString("id1779266224728"), sender.m_request.id1779266224728);
        dataFlowEvent.setData(QString("id1779266224368"), sender.m_request.id1779266224368);
        dataFlowEvent.setData(QString("id1779266223913"), sender.m_request.id1779266223913);
        dataFlowEvent.setData(QString("id1779266223464"), sender.m_request.id1779266223464);
        dataFlowEvent.setData(QString("id1779266307081"), sender.m_request.id1779266307081);
        dataFlowEvent.setData(QString("id1779266306783"), sender.m_request.id1779266306783);
        dataFlowEvent.setData(QString("id1779266325336"), sender.m_request.id1779266325336);
        dataFlowEvent.setData(QString("id1779266324880"), sender.m_request.id1779266324880);
        dataFlowEvent.setData(QString("id1779266223032"), sender.m_request.id1779266223032);

        for(size_t ii = 0; ii < sender.m_request.id1779263079518.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779266489464_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266489464);
            dataFlowEvent.setData(QString("id1779266489840_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266489840);
            dataFlowEvent.setData(QString("id1779266490104_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266490104);
            dataFlowEvent.setData(QString("id1779266490440_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266490440);
            dataFlowEvent.setData(QString("id1779266495104_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266495104);
            dataFlowEvent.setData(QString("id1779266495354_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266495354);
            dataFlowEvent.setData(QString("id1779266540700_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266540700);
            dataFlowEvent.setData(QString("id1779266540968_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266540968);
            dataFlowEvent.setData(QString("id1779266541273_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266541273);
            dataFlowEvent.setData(QString("id1779266541832_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266541832);
            dataFlowEvent.setData(QString("id1779266561868_%1").arg(ii+1), sender.m_request.id1779263079518[ii].id1779266561868);
        }

        dataFlowEvent.setData(QString("id1779267586921"), sender.m_request.id1779267569340.id1779267586921);
        dataFlowEvent.setData(QString("id1779267589152"), sender.m_request.id1779267569340.id1779267589152);
        dataFlowEvent.setData(QString("id1779267589769"), sender.m_request.id1779267569340.id1779267589769);
        dataFlowEvent.setData(QString("id1779267613865"), sender.m_request.id1779267569340.id1779267613865);
        dataFlowEvent.setData(QString("id1779267614249"), sender.m_request.id1779267569340.id1779267614249);
        dataFlowEvent.setData(QString("id1779267614529"), sender.m_request.id1779267569340.id1779267614529);
        dataFlowEvent.setData(QString("id1779267614697"), sender.m_request.id1779267569340.id1779267614697);
        dataFlowEvent.setData(QString("id1779267614857"), sender.m_request.id1779267569340.id1779267614857);
        dataFlowEvent.setData(QString("id1779267642625"), sender.m_request.id1779267569340.id1779267642625);
        dataFlowEvent.setData(QString("id1779267643113"), sender.m_request.id1779267569340.id1779267643113);
        dataFlowEvent.setData(QString("id1779267643637"), sender.m_request.id1779267569340.id1779267643637);
        dataFlowEvent.setData(QString("id1779267643841"), sender.m_request.id1779267569340.id1779267643841);
        dataFlowEvent.setData(QString("id1779267644281"), sender.m_request.id1779267569340.id1779267644281);
        dataFlowEvent.setData(QString("id1779267647065"), sender.m_request.id1779267569340.id1779267647065);
        dataFlowEvent.setData(QString("id1779267647408"), sender.m_request.id1779267569340.id1779267647408);
        dataFlowEvent.setData(QString("id1779267692008"), sender.m_request.id1779267569340.id1779267692008);
        dataFlowEvent.setData(QString("id1779267804734"), sender.m_request.id1779267804734);
        dataFlowEvent.setData(QString("id1779267946561"), sender.m_request.id1779267926003.id1779267946561);
        dataFlowEvent.setData(QString("id1779267946993"), sender.m_request.id1779267926003.id1779267946993);
        dataFlowEvent.setData(QString("id1779267947681"), sender.m_request.id1779267926003.id1779267947681);
        dataFlowEvent.setData(QString("id1779267947881"), sender.m_request.id1779267926003.id1779267947881);
        dataFlowEvent.setData(QString("id1779267948057"), sender.m_request.id1779267926003.id1779267948057);
        dataFlowEvent.setData(QString("id1779267948233"), sender.m_request.id1779267926003.id1779267948233);
        dataFlowEvent.setData(QString("id1779267948489"), sender.m_request.id1779267926003.id1779267948489);
        dataFlowEvent.setData(QString("id1779267948709"), sender.m_request.id1779267926003.id1779267948709);
        dataFlowEvent.setData(QString("id1779267948969"), sender.m_request.id1779267926003.id1779267948969);
        dataFlowEvent.setData(QString("id1779267949313"), sender.m_request.id1779267926003.id1779267949313);
        dataFlowEvent.setData(QString("id1779267950161"), sender.m_request.id1779267926003.id1779267950161);
        dataFlowEvent.setData(QString("id1779267950409"), sender.m_request.id1779267926003.id1779267950409);
        dataFlowEvent.setData(QString("id1779267950721"), sender.m_request.id1779267926003.id1779267950721);
        dataFlowEvent.setData(QString("id1779267951186"), sender.m_request.id1779267926003.id1779267951186);
        dataFlowEvent.setData(QString("id1779267951713"), sender.m_request.id1779267926003.id1779267951713);
        dataFlowEvent.setData(QString("id1779267952153"), sender.m_request.id1779267926003.id1779267952153);
        dataFlowEvent.setData(QString("id1779268521905"), sender.m_request.id1779268521905);

        for(size_t ii = 0; ii < sender.m_request.id1779268222537.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779268356274_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268356274);
            dataFlowEvent.setData(QString("id1779268356467_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268356467);
            dataFlowEvent.setData(QString("id1779268356761_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268356761);
            dataFlowEvent.setData(QString("id1779268357145_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268357145);
            dataFlowEvent.setData(QString("id1779268357489_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268357489);
            dataFlowEvent.setData(QString("id1779268357713_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268357713);
            dataFlowEvent.setData(QString("id1779268357905_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268357905);
            dataFlowEvent.setData(QString("id1779268358129_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268358129);
            dataFlowEvent.setData(QString("id1779268358322_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268358322);
            dataFlowEvent.setData(QString("id1779268358554_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268358554);
            dataFlowEvent.setData(QString("id1779268358769_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268358769);
            dataFlowEvent.setData(QString("id1779268358961_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268358961);
            dataFlowEvent.setData(QString("id1779268359233_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268359233);
            dataFlowEvent.setData(QString("id1779268359497_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268359497);
            dataFlowEvent.setData(QString("id1779268359665_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268359665);
            dataFlowEvent.setData(QString("id1779268413865_%1").arg(ii+1), sender.m_request.id1779268222537[ii].id1779268413865);
        }


        // tail数据流
        dataFlowEvent.setData(QString("jyh"), tail.jyh);

        if(m_eventAdmin) m_eventAdmin->setEvent(dataFlowEvent);
			if(m_eventAdmin)
                m_eventAdmin->postEvent(dataFlowEvent);
        }
        if(ack == 1)
        {
            //数据原样返回给发送方
            head.sid = head_rid;
            head.rid = head_sid;
            head.ack = 0;
            head.isack = 1;

            //第一次打包用于获取tail的数据，防止head数据错误
            auto getTailData = head;
            std::vector<char> sendData = sender.pack(librglzycszt::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(librglzycszt::CommandRequest, head, tail, m_big_endian_jx);

            QByteArray byteArray(sendData.data(), sendData.size());
            int ctype = event.data("ctype").toInt();

            MsgData paramChangeEvent(RXTopics::SendCommadAll_network, QString());
            paramChangeEvent.setData("data", byteArray);
            if(ctype == 0 || ctype == 1)
            {
                QString sendIp = event.data("sendip").toString();
                int sendPort = event.data("sendport").toInt();
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("sendip", sendIp);
                paramChangeEvent.setData("sendport", sendPort);
            }
            else if(ctype == 2)
            {
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("rid_422", event.data(QString("rid_422")));

            }
            bool ok;
            paramChangeEvent.setData("sid", event.data(QString("head_rid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("rid", event.data(QString("head_sid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("cmdcode", event.data(QString("head_cmdcode")));
            paramChangeEvent.setData("cmdname", event.data(QString("cmdname")));

            if(m_eventAdmin)
                m_eventAdmin->postEvent(paramChangeEvent);
        }
        else if(ack == 2)
        {
            //数据原样返回给发送方
            head.sid = head_rid;
            head.rid = head_sid;
            head.ack = 0;
            head.isack = 1;

            //第一次打包用于获取tail的数据，防止head数据错误
            auto getTailData = head;
            std::vector<char> sendData = sender.pack(librglzycszt::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(librglzycszt::CommandRequest, head, tail, m_big_endian_jx);

            QByteArray byteArray(sendData.data(), sendData.size());
            int ctype = event.data("ctype").toInt();

            MsgData paramChangeEvent(RXTopics::SendCommadAll_network, QString());
            paramChangeEvent.setData("data", byteArray);
            if(ctype == 0 || ctype == 1)
            {
                QString sendIp = event.data("sendip").toString();
                int sendPort = event.data("sendport").toInt();
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("sendip", sendIp);
                paramChangeEvent.setData("sendport", sendPort);
            }
            else if(ctype == 2)
            {
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("rid_422", event.data(QString("rid_422")));

            }
            bool ok;
            paramChangeEvent.setData("sid", event.data(QString("head_rid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("rid", event.data(QString("head_sid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("cmdcode", event.data(QString("head_cmdcode")));
            paramChangeEvent.setData("cmdname", event.data(QString("cmdname")));

            if(m_eventAdmin)
                m_eventAdmin->postEvent(paramChangeEvent);

            //执行完毕后发送执行完成状态
            head.isack = 8;
            auto getTailData_1 = head;
            std::vector<char> sendData_1 = sender.pack(librglzycszt::CommandRequest, getTailData_1, tail, m_big_endian_jx);

            jyh = 0;
            for (char byte : sendData_1) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);
            auto getTailData_2 = head;
            sendData_1 = sender.pack(librglzycszt::CommandRequest, getTailData_2, tail, m_big_endian_jx);

            QByteArray byteArray_1(sendData_1.data(), sendData_1.size());
            int ctype_1 = event.data("ctype").toInt();

            MsgData paramChangeEvent_1(RXTopics::SendCommadAll_network, QString());
            paramChangeEvent_1.setData("data", byteArray_1);
            if(ctype_1 == 0 || ctype_1 == 1)
            {
                QString sendIp = event.data("sendip").toString();
                int sendPort = event.data("sendport").toInt();
                paramChangeEvent_1.setData("ctype", ctype_1);
                paramChangeEvent_1.setData("sendip", sendIp);
                paramChangeEvent_1.setData("sendport", sendPort);
            }
            else if(ctype_1 == 2)
            {
                paramChangeEvent_1.setData("ctype", ctype_1);
                paramChangeEvent_1.setData("rid_422", event.data(QString("rid_422")));

            }
            paramChangeEvent_1.setData("sid", event.data(QString("head_rid")).toString().toLongLong(&ok, 16));
            paramChangeEvent_1.setData("rid", event.data(QString("head_sid")).toString().toLongLong(&ok, 16));
            paramChangeEvent_1.setData("cmdcode", event.data(QString("head_cmdcode")));
            paramChangeEvent_1.setData("cmdname", event.data(QString("cmdname")));

            if(m_eventAdmin)
                m_eventAdmin->postEvent(paramChangeEvent_1);
        }
		else if(ack == 3)
        {
            //数据原样返回给发送方
            head.sid = head_rid;
            head.rid = head_sid;
            head.ack = 0;
            head.isack = 1;

            //合并帧体
            QByteArray headData;
            headData.resize(sizeof(librglzycszt::Head));
            memcpy(headData.data(), &head, sizeof(librglzycszt::Head));

            int jyh = 0;
            for (char byte : headData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);
            headData.resize(headData.size() + sizeof(jyh)); // 扩展空间
            memcpy(headData.data() + headData.size() - sizeof(jyh), &jyh, sizeof(jyh));

            int ctype = event.data("ctype").toInt();
            MsgData paramChangeEvent(RXTopics::SendCommadAll_network, QString());
            paramChangeEvent.setData("data", headData);
            if(ctype == 0 || ctype == 1)
            {
                QString sendIp = event.data("sendip").toString();
                int sendPort = event.data("sendport").toInt();
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("sendip", sendIp);
                paramChangeEvent.setData("sendport", sendPort);
            }
            else if(ctype == 2)
            {
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("rid_422", event.data(QString("rid_422")));

            }
            bool ok;
            paramChangeEvent.setData("sid", event.data(QString("head_rid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("rid", event.data(QString("head_sid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("cmdcode", event.data(QString("head_cmdcode")));
            paramChangeEvent.setData("cmdname", event.data(QString("cmdname")));

            if(m_eventAdmin)
                m_eventAdmin->postEvent(paramChangeEvent);
        }
        else if(ack == 4)
        {
            //数据原样返回给发送方
            head.sid = head_rid;
            head.rid = head_sid;
            head.ack = 0;
            head.isack = 1;

            //合并帧体
            QByteArray headData;
            headData.resize(sizeof(librglzycszt::Head));
            memcpy(headData.data(), &head, sizeof(librglzycszt::Head));

            int jyh = 0;
            for (char byte : headData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);
            headData.resize(headData.size() + sizeof(jyh)); // 扩展空间
            memcpy(headData.data() + headData.size() - sizeof(jyh), &jyh, sizeof(jyh));

            int ctype = event.data("ctype").toInt();
            MsgData paramChangeEvent(RXTopics::SendCommadAll_network, QString());
            paramChangeEvent.setData("data", headData);
            if(ctype == 0 || ctype == 1)
            {
                QString sendIp = event.data("sendip").toString();
                int sendPort = event.data("sendport").toInt();
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("sendip", sendIp);
                paramChangeEvent.setData("sendport", sendPort);
            }
            else if(ctype == 2)
            {
                paramChangeEvent.setData("ctype", ctype);
                paramChangeEvent.setData("rid_422", event.data(QString("rid_422")));

            }
            bool ok;
            paramChangeEvent.setData("sid", event.data(QString("head_rid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("rid", event.data(QString("head_sid")).toString().toLongLong(&ok, 16));
            paramChangeEvent.setData("cmdcode", event.data(QString("head_cmdcode")));
            paramChangeEvent.setData("cmdname", event.data(QString("cmdname")));

            if(m_eventAdmin)
                m_eventAdmin->postEvent(paramChangeEvent);

            //执行完毕后发送执行完成状态
            head.isack = 8;

            //合并帧体
            QByteArray headData_1;
            headData_1.resize(sizeof(librglzycszt::Head));
            memcpy(headData_1.data(), &head, sizeof(librglzycszt::Head));

            int jyh_1 = 0;
            for (char byte : headData_1) {
                jyh_1 += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh_1);
            headData_1.resize(headData_1.size() + sizeof(jyh_1)); // 扩展空间
            memcpy(headData_1.data() + headData_1.size() - sizeof(jyh_1), &jyh_1, sizeof(jyh_1));

            int ctype_1 = event.data("ctype").toInt();
            MsgData paramChangeEvent_1(RXTopics::SendCommadAll_network, QString());
            paramChangeEvent_1.setData("data", headData_1);
            if(ctype_1 == 0 || ctype_1 == 1)
            {
                QString sendIp = event.data("sendip").toString();
                int sendPort = event.data("sendport").toInt();
                paramChangeEvent_1.setData("ctype", ctype_1);
                paramChangeEvent_1.setData("sendip", sendIp);
                paramChangeEvent_1.setData("sendport", sendPort);
            }
            else if(ctype_1 == 2)
            {
                paramChangeEvent_1.setData("ctype", ctype_1);
                paramChangeEvent_1.setData("rid_422", event.data(QString("rid_422")));

            }
            paramChangeEvent_1.setData("sid", event.data(QString("head_rid")).toString().toLongLong(&ok, 16));
            paramChangeEvent_1.setData("rid", event.data(QString("head_sid")).toString().toLongLong(&ok, 16));
            paramChangeEvent_1.setData("cmdcode", event.data(QString("head_cmdcode")));
            paramChangeEvent_1.setData("cmdname", event.data(QString("cmdname")));

            if(m_eventAdmin)
                m_eventAdmin->postEvent(paramChangeEvent_1);
        }

		

    }
    else//接收者的数据
    {
        for(int i = 0; i < m_recvierPzxbs.size(); ++i)
        {
            if(event.topic() == QString("rx/network/recvallcommd/%1/3F47").arg(m_recvierPzxbs.at(i)))
            {
                int64_t isack = event.data("head_isack").toLongLong();
                int64_t ack = event.data("head_ack").toLongLong();
                int64_t head_sid = event.data("head_sid").toLongLong();
                int64_t head_rid = event.data("head_rid").toLongLong();
                QString sid_str = QString::number(head_sid, 16).toUpper();
                QString rid_str = QString::number(head_rid, 16).toUpper();
				int64_t head_num = event.data("head_num").toLongLong();
                QByteArray array = event.data("data").toByteArray();

                librglzycszt::rglzycsztRecvier recvier;
                librglzycszt::Head head;
                librglzycszt::Tail tail;
                recvier.unpack(head, tail, array.data(), array.size(), false);  //打包成qvariatmap

                //已经将协议接收并解析到recvier的结构体中，这里写程序的业务代码，上面函数最后一个参数是大小端，根据业务自行调整
                if(isack == 1)//指令响应
                {

                    MsgData paramChangeEvent(QString("%1/3F47_response").arg(m_recvierPzxbs.at(i)), QString());

            /////////////////////////////////////////////////////////////////////////
            // 变量名
            QVariantMap tData;
            tData.insert("isack", 1);
            paramChangeEvent.setData("tdata", tData);


            /////////////////////////////////////////////////////////////////////////
            // 变量别名
            QVariantMap tData1;
            tData1.insert("isack", 1);
            paramChangeEvent.setData("tdata1", tData1);



                    tData1.insert("cmdcode", "3F47");
                    paramChangeEvent.setData("cmdcode", "3F47");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);


                    QString topic = "datapool/"  + sid_str + "/" + "3F47";
                    MsgData dataFlowEvent(topic, QString());

            /////////////////////////////////////////////////////////////////////////
            // head数据流
            dataFlowEvent.setData(QString("id17788240028040"), head.id17788240028040);
            dataFlowEvent.setData(QString("id17788240028041"), head.id17788240028041);
            dataFlowEvent.setData(QString("sid"), head.sid);
            dataFlowEvent.setData(QString("rid"), head.rid);
            dataFlowEvent.setData(QString("num"), head.num);
            dataFlowEvent.setData(QString("rand"), head.rand);
            dataFlowEvent.setData(QString("cmdcode"), head.cmdcode);
            dataFlowEvent.setData(QString("ack"), head.ack);
            dataFlowEvent.setData(QString("isack"), head.isack);

            // body数据流

            // tail数据流
            dataFlowEvent.setData(QString("jyh"), tail.jyh);

            if(m_eventAdmin) m_eventAdmin->setEvent(dataFlowEvent);

                }
                else if(isack == 2 || isack == 7 || isack == 8 || isack == 9)//指令执行结果
                {

                    MsgData paramChangeEvent(QString("%1/3F47_result").arg(m_recvierPzxbs.at(i)), QString());

            /////////////////////////////////////////////////////////////////////////
            // 变量名
            QVariantMap tData;
            tData.insert("isack", isack);
            paramChangeEvent.setData("tdata", tData);


            /////////////////////////////////////////////////////////////////////////
            // 变量别名
            QVariantMap tData1;
            tData1.insert("isack", isack);
            paramChangeEvent.setData("tdata1", tData1);



                    tData1.insert("cmdcode", "3F47");
                    paramChangeEvent.setData("cmdcode", "3F47");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);

                    QString topic = "datapool/"  + sid_str + "/" + "3F47";
                    MsgData dataFlowEvent(topic, QString());

            /////////////////////////////////////////////////////////////////////////
            // head数据流
            dataFlowEvent.setData(QString("id17788240028040"), head.id17788240028040);
            dataFlowEvent.setData(QString("id17788240028041"), head.id17788240028041);
            dataFlowEvent.setData(QString("sid"), head.sid);
            dataFlowEvent.setData(QString("rid"), head.rid);
            dataFlowEvent.setData(QString("num"), head.num);
            dataFlowEvent.setData(QString("rand"), head.rand);
            dataFlowEvent.setData(QString("cmdcode"), head.cmdcode);
            dataFlowEvent.setData(QString("ack"), head.ack);
            dataFlowEvent.setData(QString("isack"), head.isack);

            // body数据流

            // tail数据流
            dataFlowEvent.setData(QString("jyh"), tail.jyh);

            if(m_eventAdmin) m_eventAdmin->setEvent(dataFlowEvent);
                }

                break;
            }
        }
    }
}
