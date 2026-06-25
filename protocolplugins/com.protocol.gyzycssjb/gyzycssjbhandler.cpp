#include "gyzycssjbhandler.h"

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


gyzycssjbHandler::gyzycssjbHandler(ctkPluginContext *context, QObject *parent) :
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


    //3309,B09/144F_sender 这个是流程控制插件发送过来赋值的，RXTopics::RecvCommadAll_network这个是接收通信插件发送来的其他分系统上报的
    QString pzxbs = "3309,B09";
    QStringList pzxbsList = pzxbs.split(",",QString::SkipEmptyParts);
    for(int i = 0; i < pzxbsList.size(); ++i)
    {
        if(i == 0)
        {
            m_mainPzx = pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/144F_sender", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/144F_reporter", this);
            m_eventAdmin->setSubscriptionEvent(pzxbsList.at(i)+"/144F_resulter", this);

            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(m_mainPzx).arg("144F"), this);
            m_senderPzxbs = pzxbsList.at(i)+"/144F_sender";
            m_reporterPzxbs = pzxbsList.at(i)+"/144F_reporter";
            m_resulterPzxbs = pzxbsList.at(i)+"/144F_resulter";
        }
        else
        {
            m_recvierPzxbs << pzxbsList.at(i);
            m_eventAdmin->setSubscriptionEvent(QString("rx/network/recvallcommd/%1/%2").arg(pzxbsList.at(i)).arg("144F"), this);
        }
    }
}

gyzycssjbHandler::~gyzycssjbHandler()
{

}

void gyzycssjbHandler::handleEvent(const MsgData &event)
{
    //当前处理在线程中
    if(event.topic() == m_reporterPzxbs)
    {
        libgyzycssjb::Response response;


        libgyzycssjb::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libgyzycssjb::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libgyzycssjb::gyzycssjbSender sender;
        sender.m_response = response;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libgyzycssjb::CommandResponse, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libgyzycssjb::CommandResponse, head, tail, big_endian);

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
        libgyzycssjb::Result result;


        libgyzycssjb::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libgyzycssjb::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libgyzycssjb::gyzycssjbSender sender;
        sender.m_result = result;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libgyzycssjb::CommandResult, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libgyzycssjb::CommandResult, head, tail, big_endian);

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
        libgyzycssjb::Request request;
        request.id1779258560988 = event.data(QString("id1779258560988")).toString().toULongLong();
        

        for(int i = 0; i < event.data(QString("id1779258562212")).toString().toULongLong(); ++i) {
            libgyzycssjb::Id1779258562212 array_1;
            array_1.id1779258961916 = event.data(QString("id1779258961916_%1").arg(i+1)).toString().toInt();
            request.id1779258562212.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779258562371")).toString().toULongLong(); ++i) {
            libgyzycssjb::Id1779258562371 array_1;
            array_1.id1779258962668 = event.data(QString("id1779258962668_%1").arg(i+1)).toString().toInt();
            request.id1779258562371.push_back(array_1);
        }

        request.id1779258562531.id1779258963581 = event.data(QString("id1779258963581")).toString().toUInt();
        request.id1779258562531.id1779259705948 = event.data(QString("id1779259705948")).toString().toUInt();
        request.id1779258562531.id1779259706740 = event.data(QString("id1779259706740")).toString().toUInt();
        request.id1779258562531.id1779259711261 = event.data(QString("id1779259711261")).toString().toUInt();
        request.id1779258562531.id1779259711836 = event.data(QString("id1779259711836")).toString().toUInt();
        request.id1779258562531.id1779259712004 = event.data(QString("id1779259712004")).toString().toUInt();
        request.id1779258562531.id1779259712172 = event.data(QString("id1779259712172")).toString().toUInt();
        request.id1779258562531.id1779259712332 = event.data(QString("id1779259712332")).toString().toUInt();
        request.id1779258562531.id1779259712500 = event.data(QString("id1779259712500")).toString().toUInt();
        request.id1779258562531.id1779259712668 = event.data(QString("id1779259712668")).toString().toUInt();
        request.id1779258562531.id1779259712828 = event.data(QString("id1779259712828")).toString().toUInt();
        request.id1779258562531.id1779259712988 = event.data(QString("id1779259712988")).toString().toUInt();
        request.id1779258562531.id1779259713164 = event.data(QString("id1779259713164")).toString().toUInt();
        request.id1779258562531.id1779259713348 = event.data(QString("id1779259713348")).toString().toUInt();
        request.id1779258562531.id1779259714605 = event.data(QString("id1779259714605")).toString().toUInt();
        request.id1779258562531.id1779259714780 = event.data(QString("id1779259714780")).toString().toUInt();
        request.id1779258562675 = event.data(QString("id1779258562675")).toString().toInt();
        request.id1779258562827 = event.data(QString("id1779258562827")).toString().toInt();
        request.id1779258562979 = event.data(QString("id1779258562979")).toString().toInt();
        request.id1779258563147 = event.data(QString("id1779258563147")).toString().toInt();
        request.id1779258563275.id1779260174564 = event.data(QString("id1779260174564")).toString().toUInt();
        request.id1779258563275.id1779260174932 = event.data(QString("id1779260174932")).toString().toUInt();
        

        for(int i = 0; i < event.data(QString("id1779258563419")).toString().toULongLong(); ++i) {
            libgyzycssjb::Id1779258563419 array_1;
            

            for(int ii = 0; ii < event.data(QString("id1779260241941_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260241941 array_2;
                array_2.id1779415831650 = event.data(QString("id1779415831650_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260241941.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260348901_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260348901 array_2;
                array_2.id1779416235324 = event.data(QString("id1779416235324_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260348901.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260348500_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260348500 array_2;
                array_2.id1779416236370 = event.data(QString("id1779416236370_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260348500.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260643222_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260643222 array_2;
                array_2.id1779416238106 = event.data(QString("id1779416238106_%1_%2").arg(i+1).arg(ii+1)).toString().toUInt();
                array_1.id1779260643222.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260662909_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260662909 array_2;
                array_2.id1779416240186 = event.data(QString("id1779416240186_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260662909.push_back(array_2);
            }

            request.id1779258563419.push_back(array_1);
        }

        

        for(int i = 0; i < event.data(QString("id1779258636916")).toString().toULongLong(); ++i) {
            libgyzycssjb::Id1779258636916 array_1;
            

            for(int ii = 0; ii < event.data(QString("id1779260759197_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260759197 array_2;
                array_2.id1779416451315 = event.data(QString("id1779416451315_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260759197.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260759525_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260759525 array_2;
                array_2.id1779416462235 = event.data(QString("id1779416462235_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260759525.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260763661_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260763661 array_2;
                array_2.id1779416476482 = event.data(QString("id1779416476482_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260763661.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260763894_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260763894 array_2;
                array_2.id1779416486779 = event.data(QString("id1779416486779_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260763894.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260765589_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260765589 array_2;
                array_2.id1779416503083 = event.data(QString("id1779416503083_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260765589.push_back(array_2);
            }

            

            for(int ii = 0; ii < event.data(QString("id1779260846327_%1").arg(i+1)).toString().toULongLong(); ++ii) {
                libgyzycssjb::Id1779260846327 array_2;
                array_2.id1779416512587 = event.data(QString("id1779416512587_%1_%2").arg(i+1).arg(ii+1)).toString().toFloat();
                array_1.id1779260846327.push_back(array_2);
            }

            request.id1779258636916.push_back(array_1);
        }



        libgyzycssjb::Head head;
        strcpy(head.id17788240028040, event.data(QString("id17788240028040")).toString().toLocal8Bit().constData());
        head.id17788240028041 = event.data(QString("id17788240028041")).toString().toUInt();
        head.sid = event.data(QString("sid")).toString().toUInt(nullptr, 16);
        head.rid = event.data(QString("rid")).toString().toUInt(nullptr, 16);
        head.num = event.data(QString("num")).toString().toUInt();
        head.rand = event.data(QString("rand")).toString().toUInt();
        head.cmdcode = event.data(QString("cmdcode")).toString().toUInt(nullptr, 16);
        head.ack = event.data(QString("ack")).toString().toInt();
        head.isack = event.data(QString("isack")).toString().toInt();


        libgyzycssjb::Tail tail;
        tail.jyh = event.data(QString("jyh")).toString().toUInt();

        libgyzycssjb::gyzycssjbSender sender;
        sender.m_request = request;
        bool big_endian = event.data(QString("big_endian_db")).toBool();
        m_big_endian_jx = event.data(QString("big_endian_jx")).toBool();

        //第一次打包用于获取tail的数据，防止head数据错误
        auto getTailData = head;
        std::vector<char> sendData = sender.pack(libgyzycssjb::CommandRequest, getTailData, tail, big_endian);

        int jyh = 0;
        for (char byte : sendData) {
            jyh += static_cast<unsigned char>(byte);
        }
        assignTest(tail,jyh);

        sendData = sender.pack(libgyzycssjb::CommandRequest, head, tail, big_endian);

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
    else if(event.topic() == QString("rx/network/recvallcommd/%1/144F").arg(m_mainPzx)) //发送者的数据
    {
        //需要先读取头的isack，看是上报，还是响应
        QByteArray array = event.data("data").toByteArray();
        libgyzycssjb::gyzycssjbSender sender;
        libgyzycssjb::Head head;
        libgyzycssjb::Tail tail;

        int64_t isack = event.data("head_isack").toLongLong();
        int64_t ack = event.data("head_ack").toLongLong();
        int64_t head_rid = event.data("head_rid").toLongLong();

        int64_t head_sid = event.data("head_sid").toLongLong();
        QString sid_str = QString::number(head_sid, 16).toUpper();
        sender.unpack(libgyzycssjb::CommandRequest, head, tail, array.data(), array.size(), m_big_endian_jx);            //打包成qvariatmap发布，这里需要代码生成

        if(isack == 0)
        {
            QString topic = "datapool/"  + sid_str + "/" + "144F";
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
        dataFlowEvent.setData(QString("id1779258560988"), sender.m_request.id1779258560988);

        for(size_t ii = 0; ii < sender.m_request.id1779258562212.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779258961916_%1").arg(ii+1), sender.m_request.id1779258562212[ii].id1779258961916);
        }


        for(size_t ii = 0; ii < sender.m_request.id1779258562371.size(); ++ii) {
            dataFlowEvent.setData(QString("id1779258962668_%1").arg(ii+1), sender.m_request.id1779258562371[ii].id1779258962668);
        }

        dataFlowEvent.setData(QString("id1779258963581"), sender.m_request.id1779258562531.id1779258963581);
        dataFlowEvent.setData(QString("id1779259705948"), sender.m_request.id1779258562531.id1779259705948);
        dataFlowEvent.setData(QString("id1779259706740"), sender.m_request.id1779258562531.id1779259706740);
        dataFlowEvent.setData(QString("id1779259711261"), sender.m_request.id1779258562531.id1779259711261);
        dataFlowEvent.setData(QString("id1779259711836"), sender.m_request.id1779258562531.id1779259711836);
        dataFlowEvent.setData(QString("id1779259712004"), sender.m_request.id1779258562531.id1779259712004);
        dataFlowEvent.setData(QString("id1779259712172"), sender.m_request.id1779258562531.id1779259712172);
        dataFlowEvent.setData(QString("id1779259712332"), sender.m_request.id1779258562531.id1779259712332);
        dataFlowEvent.setData(QString("id1779259712500"), sender.m_request.id1779258562531.id1779259712500);
        dataFlowEvent.setData(QString("id1779259712668"), sender.m_request.id1779258562531.id1779259712668);
        dataFlowEvent.setData(QString("id1779259712828"), sender.m_request.id1779258562531.id1779259712828);
        dataFlowEvent.setData(QString("id1779259712988"), sender.m_request.id1779258562531.id1779259712988);
        dataFlowEvent.setData(QString("id1779259713164"), sender.m_request.id1779258562531.id1779259713164);
        dataFlowEvent.setData(QString("id1779259713348"), sender.m_request.id1779258562531.id1779259713348);
        dataFlowEvent.setData(QString("id1779259714605"), sender.m_request.id1779258562531.id1779259714605);
        dataFlowEvent.setData(QString("id1779259714780"), sender.m_request.id1779258562531.id1779259714780);
        dataFlowEvent.setData(QString("id1779258562675"), sender.m_request.id1779258562675);
        dataFlowEvent.setData(QString("id1779258562827"), sender.m_request.id1779258562827);
        dataFlowEvent.setData(QString("id1779258562979"), sender.m_request.id1779258562979);
        dataFlowEvent.setData(QString("id1779258563147"), sender.m_request.id1779258563147);
        dataFlowEvent.setData(QString("id1779260174564"), sender.m_request.id1779258563275.id1779260174564);
        dataFlowEvent.setData(QString("id1779260174932"), sender.m_request.id1779258563275.id1779260174932);

        for(size_t ii = 0; ii < sender.m_request.id1779258563419.size(); ++ii) {

            for(size_t iii = 0; iii < sender.m_request.id1779258563419[ii].id1779260241941.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779415831650_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258563419[ii].id1779260241941[iii].id1779415831650);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258563419[ii].id1779260348901.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416235324_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258563419[ii].id1779260348901[iii].id1779416235324);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258563419[ii].id1779260348500.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416236370_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258563419[ii].id1779260348500[iii].id1779416236370);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258563419[ii].id1779260643222.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416238106_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258563419[ii].id1779260643222[iii].id1779416238106);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258563419[ii].id1779260662909.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416240186_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258563419[ii].id1779260662909[iii].id1779416240186);
            }

        }


        for(size_t ii = 0; ii < sender.m_request.id1779258636916.size(); ++ii) {

            for(size_t iii = 0; iii < sender.m_request.id1779258636916[ii].id1779260759197.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416451315_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258636916[ii].id1779260759197[iii].id1779416451315);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258636916[ii].id1779260759525.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416462235_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258636916[ii].id1779260759525[iii].id1779416462235);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258636916[ii].id1779260763661.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416476482_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258636916[ii].id1779260763661[iii].id1779416476482);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258636916[ii].id1779260763894.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416486779_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258636916[ii].id1779260763894[iii].id1779416486779);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258636916[ii].id1779260765589.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416503083_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258636916[ii].id1779260765589[iii].id1779416503083);
            }


            for(size_t iii = 0; iii < sender.m_request.id1779258636916[ii].id1779260846327.size(); ++iii) {
                dataFlowEvent.setData(QString("id1779416512587_%1_%2").arg(ii+1).arg(iii+1), sender.m_request.id1779258636916[ii].id1779260846327[iii].id1779416512587);
            }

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
            std::vector<char> sendData = sender.pack(libgyzycssjb::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(libgyzycssjb::CommandRequest, head, tail, m_big_endian_jx);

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
            std::vector<char> sendData = sender.pack(libgyzycssjb::CommandRequest, getTailData, tail, m_big_endian_jx);

            int jyh = 0;
            for (char byte : sendData) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);

            sendData = sender.pack(libgyzycssjb::CommandRequest, head, tail, m_big_endian_jx);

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
            std::vector<char> sendData_1 = sender.pack(libgyzycssjb::CommandRequest, getTailData_1, tail, m_big_endian_jx);

            jyh = 0;
            for (char byte : sendData_1) {
                jyh += static_cast<unsigned char>(byte);
            }
            assignTest(tail,jyh);
            auto getTailData_2 = head;
            sendData_1 = sender.pack(libgyzycssjb::CommandRequest, getTailData_2, tail, m_big_endian_jx);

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
            headData.resize(sizeof(libgyzycssjb::Head));
            memcpy(headData.data(), &head, sizeof(libgyzycssjb::Head));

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
            headData.resize(sizeof(libgyzycssjb::Head));
            memcpy(headData.data(), &head, sizeof(libgyzycssjb::Head));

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
            headData_1.resize(sizeof(libgyzycssjb::Head));
            memcpy(headData_1.data(), &head, sizeof(libgyzycssjb::Head));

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
            if(event.topic() == QString("rx/network/recvallcommd/%1/144F").arg(m_recvierPzxbs.at(i)))
            {
                int64_t isack = event.data("head_isack").toLongLong();
                int64_t ack = event.data("head_ack").toLongLong();
                int64_t head_sid = event.data("head_sid").toLongLong();
                int64_t head_rid = event.data("head_rid").toLongLong();
                QString sid_str = QString::number(head_sid, 16).toUpper();
                QString rid_str = QString::number(head_rid, 16).toUpper();
				int64_t head_num = event.data("head_num").toLongLong();
                QByteArray array = event.data("data").toByteArray();

                libgyzycssjb::gyzycssjbRecvier recvier;
                libgyzycssjb::Head head;
                libgyzycssjb::Tail tail;
                recvier.unpack(head, tail, array.data(), array.size(), false);  //打包成qvariatmap

                //已经将协议接收并解析到recvier的结构体中，这里写程序的业务代码，上面函数最后一个参数是大小端，根据业务自行调整
                if(isack == 1)//指令响应
                {

                    MsgData paramChangeEvent(QString("%1/144F_response").arg(m_recvierPzxbs.at(i)), QString());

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



                    tData1.insert("cmdcode", "144F");
                    paramChangeEvent.setData("cmdcode", "144F");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);


                    QString topic = "datapool/"  + sid_str + "/" + "144F";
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

                    MsgData paramChangeEvent(QString("%1/144F_result").arg(m_recvierPzxbs.at(i)), QString());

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



                    tData1.insert("cmdcode", "144F");
                    paramChangeEvent.setData("cmdcode", "144F");
					paramChangeEvent.setData("num", head_num);
                    paramChangeEvent.setData("rid", rid_str);
                    //是返回给流程控制插件的
                    if(m_eventAdmin)
                        m_eventAdmin->postEvent(paramChangeEvent);

                    QString topic = "datapool/"  + sid_str + "/" + "144F";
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
