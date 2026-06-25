#ifndef GYZYCSSJBACTIVATOR_H
#define GYZYCSSJBACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "gyzycssjbhandler.h"

class gyzycssjbActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_gyzycssjb")
#endif
public:
    gyzycssjbActivator();
    ~gyzycssjbActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    gyzycssjbHandler *m_handler = nullptr;
};

#endif // gyzycssjbACTIVATOR_H
