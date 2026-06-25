#ifndef GLBXSZZLHANDLER_H
#define GLBXSZZLHANDLER_H

#include <ctkPluginContext.h>
#include "service/event/ctkEventHandler.h"
#include "glbxszzl.h"
#include <topics.h>
#include "service/event/ctkEventConstants.h"
#include "service/event/ctkEventAdmin.h"
#include <eventadmin/ieventadmin.h>
#include <ieventhandler.h>
#include <ilogmanager.h>
#include <QDateTime>

using namespace ExtensionSystem;
using namespace ILog;

class glbxszzlHandler : public QObject, public IEventHandler
{
    Q_OBJECT
public:
    explicit glbxszzlHandler(ctkPluginContext *context, QObject *parent = nullptr);
    ~glbxszzlHandler();

public:
    void handleEvent(const MsgData &event);
private:
    ctkPluginContext *m_context = nullptr;
    IEventAdmin *m_eventAdmin = nullptr;
    ILogManager *m_logAdmin = nullptr;
    bool m_big_endian_jx = false;
    QString m_senderPzxbs;
    QString m_reporterPzxbs;
    QString m_resulterPzxbs;
    QString m_mainPzx;
    QStringList m_recvierPzxbs;
};

#endif // GLBXSZZLHANDLER_H
