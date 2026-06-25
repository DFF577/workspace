#include "zmohzycsshandler.h"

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


zmohzycssHandler::zmohzycssHandler(ctkPluginContext *context, QObject *parent) :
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


    //8309,B09/338F_sender 这个是流程控制插件发送过来赋值的，RXTopics::RecvCommadAll_network这个是接收通信插件发送来的其他分系统上报的
    QString pzxbs = "8309,B09";
    QStringList pzxbsList = pzxbs.split(",",QString::SkipEmptyParts);
    for(int i = 0; i < pzxbsList.size(); ++i)
    {
        if(i == 0)
        {
            m_mainPzx = pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/338F_sender", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/338F_reporter", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/338F_resulter", this);

            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(m_mainPzx).arg("338F"), this);
            m_senderPzxbs = pzxbsList.at(i)+"/338F_sender";
            m_reporterPzxbs = pzxbsList.at(i)+"/338F_reporter";
            m_resulterPzxbs = pzxbsList.at(i)+"/338F_resulter";
        }
        else
        {
            m_recvierPzxbs << pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(pzxbsList.at(i)).arg("338F"), this);
        }
    }
}

zmohzycssHandler::~zmohzycssHandler()
{

}

void zmohzycssHandler::handleEvent(const MsgData &event)
{
    //当前处理在线程中
    if(event.topic() == m_reporterPzxbs)
    {
        libzmohzycss::Response response;


        libzmohzycss::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libzmohzycss::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libzmohzycss::zmohzycssSender sender;
        sender.m_response = response;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libzmohzycss::CommandResponse, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libzmohzycss::CommandResponse, head, tail, big_endian);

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
        libzmohzycss::Result result;


        libzmohzycss::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libzmohzycss::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libzmohzycss::zmohzycssSender sender;
        sender.m_result = result;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libzmohzycss::CommandResult, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libzmohzycss::CommandResult, head, tail, big_endian);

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
        libzmohzycss::Request request;
        request.id1779245056292 = event.data(QString("id1779245056292")).toString().toULongLong();
        request.id1779245056988 = event.data(QString("id1779245056988")).toString().toUInt();
        request.id1779245057748 = event.data(QString("id1779245057748")).toString().toInt();
        request.id1779245057916 = event.data(QString("id1779245057916")).toString().toInt();
        request.id1779245058237 = event.data(QString("id1779245058237")).toString().toInt();
        request.id1779245058404 = event.data(QString("id1779245058404")).toString().toFloat();
        request.id1779245058564 = event.data(QString("id1779245058564")).toString().toFloat();
        request.id1779245058716 = event.data(QString("id1779245058716")).toString().toFloat();
        request.id1779245260428 = event.data(QString("id1779245260428")).toString().toUInt();
        request.id1779245260580 = event.data(QString("id1779245260580")).toString().toFloat();
        request.id1779245260740 = event.data(QString("id1779245260740")).toString().toFloat();
        request.id1779245260892 = event.data(QString("id1779245260892")).toString().toFloat();
        request.id1779245261036 = event.data(QString("id1779245261036")).toString().toFloat();
        request.id1779245261204 = event.data(QString("id1779245261204")).toString().toFloat();
        request.id1779245261364 = event.data(QString("id1779245261364")).toString().toFloat();
        request.id1779245331852 = event.data(QString("id1779245331852")).toString().toFloat();
        request.id1779245332012 = event.data(QString("id1779245332012")).toString().toFloat();
        request.id1779245332164 = event.data(QString("id1779245332164")).toString().toFloat();
        request.id1779245332316 = event.data(QString("id1779245332316")).toString().toFloat();
        

        for(int i = 0; i < event.data(QString("id1779246923917")).toString().toULongLong(); ++i) {
            libzmohzycss::Id1779246923917 array_1;
            array_1.id1779246976333 = event.data(QString("id1779246976333_%1").arg(i+1)).toString().toFloat();
            array_1.id1779246976885 = event.data(QString("id1779246976885_%1").arg(i+1)).toString().toFloat();
            request.id1779246923917.push_back(array_1);
        }

        request.id1779247406781 = event.data(QString("id1779247406781")).toString().toUInt();
        request.id1779247407214 = event.data(QString("id1779247407214")).toString().toInt();
        request.id1779247407365 = event.data(QString("id1779247407365")).toString().toInt();
        request.id1779247407558 = event.data(QString("id1779247407558")).toString().toInt();
        request.id1779247407862.id1779417032003 = event.data(QString("id1779417032003")).toString().toInt();
        request.id1779247407862.id1779417032539 = event.data(QString("id1779417032539")).toString().toInt();
        request.id1779247407862.id1779417032979 = event.data(QString("id1779417032979")).toString().toInt();
        request.id1779247407862.id1779417035491 = event.data(QString("id1779417035491")).toString().toInt();
        request.id1779247407862.id1779417037635 = event.data(QString("id1779417037635")).toString().toInt();
        request.id1779247407862.id1779417038283 = event.data(QString("id1779417038283")).toString().toInt();
        request.id1779247407862.id1779417040508 = event.data(QString("id1779417040508")).toString().toInt();
        request.id1779247407862.id1779417043092 = event.data(QString("id1779417043092")).toString().toInt();
        request.id1779247407862.id1779417043491 = event.data(QString("id1779417043491")).toString().toInt();
        request.id1779247407862.id1779417047603 = event.data(QString("id1779417047603")).toString().toInt();
        request.id1779247407862.id1779417091676 = event.data(QString("id1779417091676")).toString().toInt();
        request.id1779247407862.id1779417091979 = event.data(QString("id1779417091979")).toString().toInt();
        request.id1779247407862.id1779417092283 = event.data(QString("id1779417092283")).toString().toInt();
        request.id1779247407862.id1779417131277 = event.data(QString("id1779417131277")).toString().toInt();
        request.id1779247407862.id1779417131459 = event.data(QString("id1779417131459")).toString().toInt();
        request.id1779247407862.id1779417131699 = event.data(QString("id1779417131699")).toString().toInt();
        request.id1779247408237 = event.data(QString("id1779247408237")).toString().toFloat();
        request.id1779247408526 = event.data(QString("id1779247408526")).toString().toFloat();
        request.id1779247408965 = event.data(QString("id1779247408965")).toString().toFloat();
        request.id1779247409141 = event.data(QString("id1779247409141")).toString().toFloat();
        

        for(int i = 0; i < event.data(QString("id1779247509008")).toString().toULongLong(); ++i) {
            libzmohzycss::Id1779247509008 array_1;
            array_1.id1779247566263 = event.data(QString("id1779247566263_%1").arg(i+1)).toString().toFloat();
            array_1.id1779247629726 = event.data(QString("id1779247629726_%1").arg(i+1)).toString().toFloat();
            request.id1779247509008.push_back(array_1);
        }

        request.id1779247671399 = event.data(QString("id1779247671399")).toString().toFloat();
        request.id1779247671742 = event.data(QString("id1779247671742")).toString().toFloat();
        request.id1779247671910 = event.data(QString("id1779247671910")).toString().toFloat();
        request.id1779247674358 = event.data(QString("id1779247674358")).toString().toFloat();
        request.id1779247674526 = event.data(QString("id1779247674526")).toString().toFloat();
        request.id1779247674670 = event.data(QString("id1779247674670")).toString().toFloat();
        request.id1779247674821 = event.data(QString("id1779247674821")).toString().toFloat();
        request.id1779247674973 = event.data(QString("id1779247674973")).toString().toFloat();
        request.id1779247675134 = event.data(QString("id1779247675134")).toString().toFloat();
        request.id1779247675277 = event.data(QString("id1779247675277")).toString().toFloat();
        request.id1779247767358 = event.data(QString("id1779247767358")).toString().toFloat();
        request.id1779247767517 = event.data(QString("id1779247767517")).toString().toFloat();
        request.id1779247787998 = event.data(QString("id1779247787998")).toString().toUInt();
        request.id1779247788157 = event.data(QString("id1779247788157")).toString().toUInt();


        libzmohzycss::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libzmohzycss::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libzmohzycss::zmohzycssSender sender;
        sender.m_request = request;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libzmohzycss::CommandRequest, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libzmohzycss::CommandRequest, head, tail, big_endian);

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
    else if(event.topic() == QString("rx/network/recvallcommd/%1/338F").arg(m_mainPzx)) //发送者的数据
    {
        //需要先读取头的isack，看是上报，还是响应
        QByteArray array = event.data("data").toByteArray();
        libzmohzycss::zmohzycssSender sender;
        libzmohzycss::Head head;
        libzmohzycss::Tail tail;

        int64_t isack = event.data("head_isack").toLongLong();
        int64_t ack = event.data("head_ack").toLongLong();
        int64_t head_rid = event.data("head_rid").toLongLong();

        int64_t head_sid = event.data("head_sid").toLongLong();
        QString sid_str = QString::number(head_sid, 16).toUpper();
        sender.unpack(libzmohzycss::CommandRequest, head, tail, array.data(), array.size(), m_big_endian_jx);            //打包成qvariatmap发布，这里需要代码生成

        if(isack == 0)
        {
            QString topic = "datapool/"  + sid_str + "/" + "338F";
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
        dataFlowEvent.setData(QString("id1779245056292"), sender.m_request.id1779245056292);
        dataFlowEvent.setData(QString("id1779245056988"), sender.m_request.id1779245056988);
        dataFlowEvent.setData(QString("id1779245057748"), sender.m_request.id1779245057748);
        dataFlowEvent.setData(QString("id1779245057916"), sender.m_request.id1779245057916);
        dataFlowEvent.setData(QString("id1779245058237"), sender.m_request.id1779245058237);
        dataFlowEvent.setData(QString("id1779245058404"), sender.m_request.id1779245058404);
        dataFlowEvent.setData(QString("id1779245058564"), sender.m_request.id1779245058564);
        dataFlowEvent.setData(QString("id1779245058716"), sender.m_request.id1779245058716);
        dataFlowEvent.setData(QString("id1779245260428"), sender.m_request.id1779245260428);
        dataFlowEvent.setData(QString("id1779245260580"), sender.m_request.id1779245260580);
        dataFlowEvent.setData(QString("id1779245260740"), sender.m_request.id1779245260740);
        dataFlowEvent.setData(QString("id1779245260892"), sender.m_request.id1779245260892);
        dataFlowEvent.setData(QString("id1779245261036"), sender.m_request.id1779245261036);
        dataFlowEvent.setData(QString("id1779245261204"), sender.m_request.id1779245261204);
        dataFlowEvent.setData(QString("id1779245261364"), sender.m_request.id1779245261364);
        dataFlowEvent.setData(QString("id1779245331852"), sender.m_request.id1779245331852);
        dataFlowEvent.setData(QString("id1779245332012"), sender.m_request.id1779245332012);
        dataFlowEvent.setData(QString("id1779245332164"), sender.m_request.id1779245332164);
        dataFlowEvent.setData(QString("id1779245332316"), sender.m_request.id1779245332316);

        for(size_t ii = 0; ii < sender.m_request.id1779246923917.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779246976333_%1").arg(ii+1), sender.m_request.id1779246923917[ii].id1779246976333);
            dataFlowEvent.setData(QString("id1779246976885_%1").arg(ii+1), sender.m_request.id1779246923917[ii].id1779246976885);
        }

        dataFlowEvent.setData(QString("id1779247406781"), sender.m_request.id1779247406781);
        dataFlowEvent.setData(QString("id1779247407214"), sender.m_request.id1779247407214);
        dataFlowEvent.setData(QString("id1779247407365"), sender.m_request.id1779247407365);
        dataFlowEvent.setData(QString("id1779247407558"), sender.m_request.id1779247407558);
        dataFlowEvent.setData(QString("id1779417032003"), sender.m_request.id1779247407862.id1779417032003);
        dataFlowEvent.setData(QString("id1779417032539"), sender.m_request.id1779247407862.id1779417032539);
        dataFlowEvent.setData(QString("id1779417032979"), sender.m_request.id1779247407862.id1779417032979);
        dataFlowEvent.setData(QString("id1779417035491"), sender.m_request.id1779247407862.id1779417035491);
        dataFlowEvent.setData(QString("id1779417037635"), sender.m_request.id1779247407862.id1779417037635);
        dataFlowEvent.setData(QString("id1779417038283"), sender.m_request.id1779247407862.id1779417038283);
        dataFlowEvent.setData(QString("id1779417040508"), sender.m_request.id1779247407862.id1779417040508);
        dataFlowEvent.setData(QString("id1779417043092"), sender.m_request.id1779247407862.id1779417043092);
        dataFlowEvent.setData(QString("id1779417043491"), sender.m_request.id1779247407862.id1779417043491);
        dataFlowEvent.setData(QString("id1779417047603"), sender.m_request.id1779247407862.id1779417047603);
        dataFlowEvent.setData(QString("id1779417091676"), sender.m_request.id1779247407862.id1779417091676);
        dataFlowEvent.setData(QString("id1779417091979"), sender.m_request.id1779247407862.id1779417091979);
        dataFlowEvent.setData(QString("id1779417092283"), sender.m_request.id1779247407862.id1779417092283);
        dataFlowEvent.setData(QString("id1779417131277"), sender.m_request.id1779247407862.id1779417131277);
        dataFlowEvent.setData(QString("id1779417131459"), sender.m_request.id1779247407862.id1779417131459);
        dataFlowEvent.setData(QString("id1779417131699"), sender.m_request.id1779247407862.id1779417131699);
        dataFlowEvent.setData(QString("id1779247408237"), sender.m_request.id1779247408237);
        dataFlowEvent.setData(QString("id1779247408526"), sender.m_request.id1779247408526);
        dataFlowEvent.setData(QString("id1779247408965"), sender.m_request.id1779247408965);
        dataFlowEvent.setData(QString("id1779247409141"), sender.m_request.id1779247409141);

        for(size_t ii = 0; ii < sender.m_request.id1779247509008.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779247566263_%1").arg(ii+1), sender.m_request.id1779247509008[ii].id1779247566263);
            dataFlowEvent.setData(QString("id1779247629726_%1").arg(ii+1), sender.m_request.id1779247509008[ii].id1779247629726);
        }

        dataFlowEvent.setData(QString("id1779247671399"), sender.m_request.id1779247671399);
        dataFlowEvent.setData(QString("id1779247671742"), sender.m_request.id1779247671742);
        dataFlowEvent.setData(QString("id1779247671910"), sender.m_request.id1779247671910);
        dataFlowEvent.setData(QString("id1779247674358"), sender.m_request.id1779247674358);
        dataFlowEvent.setData(QString("id1779247674526"), sender.m_request.id1779247674526);
        dataFlowEvent.setData(QString("id1779247674670"), sender.m_request.id1779247674670);
        dataFlowEvent.setData(QString("id1779247674821"), sender.m_request.id1779247674821);
        dataFlowEvent.setData(QString("id1779247674973"), sender.m_request.id1779247674973);
        dataFlowEvent.setData(QString("id1779247675134"), sender.m_request.id1779247675134);
        dataFlowEvent.setData(QString("id1779247675277"), sender.m_request.id1779247675277);
        dataFlowEvent.setData(QString("id1779247767358"), sender.m_request.id1779247767358);
        dataFlowEvent.setData(QString("id1779247767517"), sender.m_request.id1779247767517);
        dataFlowEvent.setData(QString("id1779247787998"), sender.m_request.id1779247787998);
        dataFlowEvent.setData(QString("id1779247788157"), sender.m_request.id1779247788157);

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
            std::vector<char> sendData = sender.pack(libzmohzycss::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(libzmohzycss::CommandRequest, head, tail, m_big_endian_jx);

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
            std::vector<char> sendData = sender.pack(libzmohzycss::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(libzmohzycss::CommandRequest, head, tail, m_big_endian_jx);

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
            std::vector<char> sendData_1 = sender.pack(libzmohzycss::CommandRequest, getTailData_1, tail, m_big_endian_jx);

            jyh = 0;
            for (char byte : sendData_1) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);
            auto getTailData_2 = head;
            sendData_1 = sender.pack(libzmohzycss::CommandRequest, getTailData_2, tail, m_big_endian_jx);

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
            headData.resize(sizeof(libzmohzycss::Head));
            memcpy(headData.data(), &head, sizeof(libzmohzycss::Head));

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
            headData.resize(sizeof(libzmohzycss::Head));
            memcpy(headData.data(), &head, sizeof(libzmohzycss::Head));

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
            headData_1.resize(sizeof(libzmohzycss::Head));
            memcpy(headData_1.data(), &head, sizeof(libzmohzycss::Head));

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
            if(event.topic() == QString("rx/network/recvallcommd/%1/338F").arg(m_recvierPzxbs.at(i)))
            {
                int64_t isack = event.data("head_isack").toLongLong();
                int64_t ack = event.data("head_ack").toLongLong();
                int64_t head_sid = event.data("head_sid").toLongLong();
                int64_t head_rid = event.data("head_rid").toLongLong();
                QString sid_str = QString::number(head_sid, 16).toUpper();
                QString rid_str = QString::number(head_rid, 16).toUpper();
				int64_t head_num = event.data("head_num").toLongLong();
                QByteArray array = event.data("data").toByteArray();

                libzmohzycss::zmohzycssRecvier recvier;
                libzmohzycss::Head head;
                libzmohzycss::Tail tail;
                recvier.unpack(head, tail, array.data(), array.size(), false);  //打包成qvariatmap

                //已经将协议接收并解析到recvier的结构体中，这里写程序的业务代码，上面函数最后一个参数是大小端，根据业务自行调整
                if(isack == 1)//指令响应
                {

                    MsgData paramChangeEvent(QString("%1/338F_response").arg(m_recvierPzxbs.at(i)), QString());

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



                    tData1.insert("cmdcode", "338F");
                    paramChangeEvent.setData("cmdcode", "338F");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);


                    QString topic = "datapool/"  + sid_str + "/" + "338F";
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

                    MsgData paramChangeEvent(QString("%1/338F_result").arg(m_recvierPzxbs.at(i)), QString());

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



                    tData1.insert("cmdcode", "338F");
                    paramChangeEvent.setData("cmdcode", "338F");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);

                    QString topic = "datapool/"  + sid_str + "/" + "338F";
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
