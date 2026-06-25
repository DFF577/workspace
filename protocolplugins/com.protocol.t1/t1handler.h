#ifndef T1HANDLER_H
#define T1HANDLER_H

#include <ctkPluginContext.h>
#include "service/event/ctkEventHandler.h"
#include "t1.h"
#include <topics.h>
#include "service/event/ctkEventConstants.h"
#include "service/event/ctkEventAdmin.h"
#include <eventadmin/ieventadmin.h>
#include <ieventhandler.h>
#include <ilogmanager.h>
#include <QDateTime>

using namespace ExtensionSystem;
using namespace ILog;

class t1Handler : public QObject, public IEventHandler
{
    Q_OBJECT
public:
    explicit t1Handler(ctkPluginContext *context, QObject *parent = nullptr);
    ~t1Handler();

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

#endif // T1HANDLER_H
