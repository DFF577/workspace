#ifndef GYZYCSSJBHANDLER_H
#define GYZYCSSJBHANDLER_H

#include <ctkPluginContext.h>
#include "service/event/ctkEventHandler.h"
#include "gyzycssjb.h"
#include <topics.h>
#include "service/event/ctkEventConstants.h"
#include "service/event/ctkEventAdmin.h"
#include <eventadmin/ieventadmin.h>
#include <ieventhandler.h>
#include <ilogmanager.h>
#include <QDateTime>

using namespace ExtensionSystem;
using namespace ILog;

class gyzycssjbHandler : public QObject, public IEventHandler
{
    Q_OBJECT
public:
    explicit gyzycssjbHandler(ctkPluginContext *context, QObject *parent = nullptr);
    ~gyzycssjbHandler();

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

#endif // GYZYCSSJBHANDLER_H
