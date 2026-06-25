#ifndef T1ACTIVATOR_H
#define T1ACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "t1handler.h"

class t1Activator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_t1")
#endif
public:
    t1Activator();
    ~t1Activator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    t1Handler *m_handler = nullptr;
};

#endif // t1ACTIVATOR_H
