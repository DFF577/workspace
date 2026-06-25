#include "dqyclzycshandler.h"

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


dqyclzycsHandler::dqyclzycsHandler(ctkPluginContext *context, QObject *parent) :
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


    //9709,B09/3B5F_sender 这个是流程控制插件发送过来赋值的，RXTopics::RecvCommadAll_network这个是接收通信插件发送来的其他分系统上报的
    QString pzxbs = "9709,B09";
    QStringList pzxbsList = pzxbs.split(",",QString::SkipEmptyParts);
    for(int i = 0; i < pzxbsList.size(); ++i)
    {
        if(i == 0)
        {
            m_mainPzx = pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/3B5F_sender", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/3B5F_reporter", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/3B5F_resulter", this);

            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(m_mainPzx).arg("3B5F"), this);
            m_senderPzxbs = pzxbsList.at(i)+"/3B5F_sender";
            m_reporterPzxbs = pzxbsList.at(i)+"/3B5F_reporter";
            m_resulterPzxbs = pzxbsList.at(i)+"/3B5F_resulter";
        }
        else
        {
            m_recvierPzxbs << pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(pzxbsList.at(i)).arg("3B5F"), this);
        }
    }
}

dqyclzycsHandler::~dqyclzycsHandler()
{

}

void dqyclzycsHandler::handleEvent(const MsgData &event)
{
    //当前处理在线程中
    if(event.topic() == m_reporterPzxbs)
    {
        libdqyclzycs::Response response;


        libdqyclzycs::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libdqyclzycs::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libdqyclzycs::dqyclzycsSender sender;
        sender.m_response = response;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libdqyclzycs::CommandResponse, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libdqyclzycs::CommandResponse, head, tail, big_endian);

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
        libdqyclzycs::Result result;


        libdqyclzycs::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libdqyclzycs::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libdqyclzycs::dqyclzycsSender sender;
        sender.m_result = result;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libdqyclzycs::CommandResult, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libdqyclzycs::CommandResult, head, tail, big_endian);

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
        libdqyclzycs::Request request;
        request.id1779255392346 = event.data(QString("id1779255392346")).toString().toULongLong();
        request.id1779255394290 = event.data(QString("id1779255394290")).toString().toFloat();
        request.id1779255394442 = event.data(QString("id1779255394442")).toString().toFloat();
        request.id1779255394578 = event.data(QString("id1779255394578")).toString().toFloat();
        request.id1779255394731 = event.data(QString("id1779255394731")).toString().toFloat();
        request.id1779255394866 = event.data(QString("id1779255394866")).toString().toFloat();
        request.id1779255395010 = event.data(QString("id1779255395010")).toString().toFloat();
        

        for(int i = 0; i < event.data(QString("id1779255395154")).toString().toULongLong(); ++i) {
            libdqyclzycs::Id1779255395154 array_1;
            array_1.id1779256009890 = event.data(QString("id1779256009890_%1").arg(i+1)).toString().toFloat();
            request.id1779255395154.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779255395298")).toString().toULongLong(); ++i) {
            libdqyclzycs::Id1779255395298 array_1;
            array_1.id1779256008635 = event.data(QString("id1779256008635_%1").arg(i+1)).toString().toFloat();
            request.id1779255395298.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779255395442")).toString().toULongLong(); ++i) {
            libdqyclzycs::Id1779255395442 array_1;
            array_1.id1779256007594 = event.data(QString("id1779256007594_%1").arg(i+1)).toString().toFloat();
            request.id1779255395442.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779255395586")).toString().toULongLong(); ++i) {
            libdqyclzycs::Id1779255395586 array_1;
            array_1.id1779256006882 = event.data(QString("id1779256006882_%1").arg(i+1)).toString().toFloat();
            request.id1779255395586.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779255395730")).toString().toULongLong(); ++i) {
            libdqyclzycs::Id1779255395730 array_1;
            array_1.id1779256006026 = event.data(QString("id1779256006026_%1").arg(i+1)).toString().toFloat();
            request.id1779255395730.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779255395866")).toString().toULongLong(); ++i) {
            libdqyclzycs::Id1779255395866 array_1;
            array_1.id1779256004635 = event.data(QString("id1779256004635_%1").arg(i+1)).toString().toFloat();
            request.id1779255395866.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779255396010")).toString().toULongLong(); ++i) {
            libdqyclzycs::Id1779255396010 array_1;
            array_1.id1779256003362 = event.data(QString("id1779256003362_%1").arg(i+1)).toString().toFloat();
            request.id1779255396010.push_back(array_1);
        }

        request.id1779255396154 = event.data(QString("id1779255396154")).toString().toFloat();
        request.id1779255505395 = event.data(QString("id1779255505395")).toString().toFloat();
        request.id1779255505538 = event.data(QString("id1779255505538")).toString().toFloat();
        request.id1779255505698 = event.data(QString("id1779255505698")).toString().toFloat();
        request.id1779255505842 = event.data(QString("id1779255505842")).toString().toFloat();
        request.id1779255505994 = event.data(QString("id1779255505994")).toString().toFloat();
        request.id1779255506130 = event.data(QString("id1779255506130")).toString().toFloat();
        request.id1779255506283 = event.data(QString("id1779255506283")).toString().toUInt();
        request.id1779255510570 = event.data(QString("id1779255510570")).toString().toUInt();
        request.id1779255510722 = event.data(QString("id1779255510722")).toString().toUInt();
        request.id1779255510874 = event.data(QString("id1779255510874")).toString().toUInt();
        request.id1779255511018 = event.data(QString("id1779255511018")).toString().toFloat();
        request.id1779255511138 = event.data(QString("id1779255511138")).toString().toFloat();


        libdqyclzycs::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libdqyclzycs::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libdqyclzycs::dqyclzycsSender sender;
        sender.m_request = request;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libdqyclzycs::CommandRequest, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libdqyclzycs::CommandRequest, head, tail, big_endian);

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
    else if(event.topic() == QString("rx/network/recvallcommd/%1/3B5F").arg(m_mainPzx)) //发送者的数据
    {
        //需要先读取头的isack，看是上报，还是响应
        QByteArray array = event.data("data").toByteArray();
        libdqyclzycs::dqyclzycsSender sender;
        libdqyclzycs::Head head;
        libdqyclzycs::Tail tail;

        int64_t isack = event.data("head_isack").toLongLong();
        int64_t ack = event.data("head_ack").toLongLong();
        int64_t head_rid = event.data("head_rid").toLongLong();

        int64_t head_sid = event.data("head_sid").toLongLong();
        QString sid_str = QString::number(head_sid, 16).toUpper();
        sender.unpack(libdqyclzycs::CommandRequest, head, tail, array.data(), array.size(), m_big_endian_jx);            //打包成qvariatmap发布，这里需要代码生成

        if(isack == 0)
        {
            QString topic = "datapool/"  + sid_str + "/" + "3B5F";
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
        dataFlowEvent.setData(QString("id1779255392346"), sender.m_request.id1779255392346);
        dataFlowEvent.setData(QString("id1779255394290"), sender.m_request.id1779255394290);
        dataFlowEvent.setData(QString("id1779255394442"), sender.m_request.id1779255394442);
        dataFlowEvent.setData(QString("id1779255394578"), sender.m_request.id1779255394578);
        dataFlowEvent.setData(QString("id1779255394731"), sender.m_request.id1779255394731);
        dataFlowEvent.setData(QString("id1779255394866"), sender.m_request.id1779255394866);
        dataFlowEvent.setData(QString("id1779255395010"), sender.m_request.id1779255395010);

        for(size_t ii = 0; ii < sender.m_request.id1779255395154.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779256009890_%1").arg(ii+1), sender.m_request.id1779255395154[ii].id1779256009890);
        }


        for(size_t ii = 0; ii < sender.m_request.id1779255395298.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779256008635_%1").arg(ii+1), sender.m_request.id1779255395298[ii].id1779256008635);
        }


        for(size_t ii = 0; ii < sender.m_request.id1779255395442.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779256007594_%1").arg(ii+1), sender.m_request.id1779255395442[ii].id1779256007594);
        }


        for(size_t ii = 0; ii < sender.m_request.id1779255395586.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779256006882_%1").arg(ii+1), sender.m_request.id1779255395586[ii].id1779256006882);
        }


        for(size_t ii = 0; ii < sender.m_request.id1779255395730.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779256006026_%1").arg(ii+1), sender.m_request.id1779255395730[ii].id1779256006026);
        }


        for(size_t ii = 0; ii < sender.m_request.id1779255395866.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779256004635_%1").arg(ii+1), sender.m_request.id1779255395866[ii].id1779256004635);
        }


        for(size_t ii = 0; ii < sender.m_request.id1779255396010.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779256003362_%1").arg(ii+1), sender.m_request.id1779255396010[ii].id1779256003362);
        }

        dataFlowEvent.setData(QString("id1779255396154"), sender.m_request.id1779255396154);
        dataFlowEvent.setData(QString("id1779255505395"), sender.m_request.id1779255505395);
        dataFlowEvent.setData(QString("id1779255505538"), sender.m_request.id1779255505538);
        dataFlowEvent.setData(QString("id1779255505698"), sender.m_request.id1779255505698);
        dataFlowEvent.setData(QString("id1779255505842"), sender.m_request.id1779255505842);
        dataFlowEvent.setData(QString("id1779255505994"), sender.m_request.id1779255505994);
        dataFlowEvent.setData(QString("id1779255506130"), sender.m_request.id1779255506130);
        dataFlowEvent.setData(QString("id1779255506283"), sender.m_request.id1779255506283);
        dataFlowEvent.setData(QString("id1779255510570"), sender.m_request.id1779255510570);
        dataFlowEvent.setData(QString("id1779255510722"), sender.m_request.id1779255510722);
        dataFlowEvent.setData(QString("id1779255510874"), sender.m_request.id1779255510874);
        dataFlowEvent.setData(QString("id1779255511018"), sender.m_request.id1779255511018);
        dataFlowEvent.setData(QString("id1779255511138"), sender.m_request.id1779255511138);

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
            std::vector<char> sendData = sender.pack(libdqyclzycs::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(libdqyclzycs::CommandRequest, head, tail, m_big_endian_jx);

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
            std::vector<char> sendData = sender.pack(libdqyclzycs::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(libdqyclzycs::CommandRequest, head, tail, m_big_endian_jx);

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
            std::vector<char> sendData_1 = sender.pack(libdqyclzycs::CommandRequest, getTailData_1, tail, m_big_endian_jx);

            jyh = 0;
            for (char byte : sendData_1) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);
            auto getTailData_2 = head;
            sendData_1 = sender.pack(libdqyclzycs::CommandRequest, getTailData_2, tail, m_big_endian_jx);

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
            headData.resize(sizeof(libdqyclzycs::Head));
            memcpy(headData.data(), &head, sizeof(libdqyclzycs::Head));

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
            headData.resize(sizeof(libdqyclzycs::Head));
            memcpy(headData.data(), &head, sizeof(libdqyclzycs::Head));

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
            headData_1.resize(sizeof(libdqyclzycs::Head));
            memcpy(headData_1.data(), &head, sizeof(libdqyclzycs::Head));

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
            if(event.topic() == QString("rx/network/recvallcommd/%1/3B5F").arg(m_recvierPzxbs.at(i)))
            {
                int64_t isack = event.data("head_isack").toLongLong();
                int64_t ack = event.data("head_ack").toLongLong();
                int64_t head_sid = event.data("head_sid").toLongLong();
                int64_t head_rid = event.data("head_rid").toLongLong();
                QString sid_str = QString::number(head_sid, 16).toUpper();
                QString rid_str = QString::number(head_rid, 16).toUpper();
				int64_t head_num = event.data("head_num").toLongLong();
                QByteArray array = event.data("data").toByteArray();

                libdqyclzycs::dqyclzycsRecvier recvier;
                libdqyclzycs::Head head;
                libdqyclzycs::Tail tail;
                recvier.unpack(head, tail, array.data(), array.size(), false);  //打包成qvariatmap

                //已经将协议接收并解析到recvier的结构体中，这里写程序的业务代码，上面函数最后一个参数是大小端，根据业务自行调整
                if(isack == 1)//指令响应
                {

                    MsgData paramChangeEvent(QString("%1/3B5F_response").arg(m_recvierPzxbs.at(i)), QString());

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



                    tData1.insert("cmdcode", "3B5F");
                    paramChangeEvent.setData("cmdcode", "3B5F");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);


                    QString topic = "datapool/"  + sid_str + "/" + "3B5F";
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

                    MsgData paramChangeEvent(QString("%1/3B5F_result").arg(m_recvierPzxbs.at(i)), QString());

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



                    tData1.insert("cmdcode", "3B5F");
                    paramChangeEvent.setData("cmdcode", "3B5F");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);

                    QString topic = "datapool/"  + sid_str + "/" + "3B5F";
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
