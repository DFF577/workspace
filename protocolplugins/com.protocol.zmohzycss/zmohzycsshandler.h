#ifndef ZMOHZYCSSHANDLER_H
#define ZMOHZYCSSHANDLER_H

#include <ctkPluginContext.h>
#include "service/event/ctkEventHandler.h"
#include "zmohzycss.h"
#include <topics.h>
#include "service/event/ctkEventConstants.h"
#include "service/event/ctkEventAdmin.h"
#include <eventadmin/ieventadmin.h>
#include <ieventhandler.h>
#include <ilogmanager.h>
#include <QDateTime>

using namespace ExtensionSystem;
using namespace ILog;

class zmohzycssHandler : public QObject, public IEventHandler
{
    Q_OBJECT
public:
    explicit zmohzycssHandler(ctkPluginContext *context, QObject *parent = nullptr);
    ~zmohzycssHandler();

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

#endif // ZMOHZYCSSHANDLER_H
