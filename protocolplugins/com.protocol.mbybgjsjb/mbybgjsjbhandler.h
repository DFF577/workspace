#ifndef MBYBGJSJBHANDLER_H
#define MBYBGJSJBHANDLER_H

#include <ctkPluginContext.h>
#include "service/event/ctkEventHandler.h"
#include "mbybgjsjb.h"
#include <topics.h>
#include "service/event/ctkEventConstants.h"
#include "service/event/ctkEventAdmin.h"
#include <eventadmin/ieventadmin.h>
#include <ieventhandler.h>
#include <ilogmanager.h>
#include <QDateTime>

using namespace ExtensionSystem;
using namespace ILog;

class mbybgjsjbHandler : public QObject, public IEventHandler
{
    Q_OBJECT
public:
    explicit mbybgjsjbHandler(ctkPluginContext *context, QObject *parent = nullptr);
    ~mbybgjsjbHandler();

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

#endif // MBYBGJSJBHANDLER_H
