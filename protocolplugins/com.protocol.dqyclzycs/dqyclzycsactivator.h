#ifndef DQYCLZYCSACTIVATOR_H
#define DQYCLZYCSACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "dqyclzycshandler.h"

class dqyclzycsActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_dqyclzycs")
#endif
public:
    dqyclzycsActivator();
    ~dqyclzycsActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    dqyclzycsHandler *m_handler = nullptr;
};

#endif // dqyclzycsACTIVATOR_H
