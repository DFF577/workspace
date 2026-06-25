#ifndef LCJTDZTYACTIVATOR_H
#define LCJTDZTYACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "lcjtdztyhandler.h"

class lcjtdztyActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_lcjtdzty")
#endif
public:
    lcjtdztyActivator();
    ~lcjtdztyActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    lcjtdztyHandler *m_handler = nullptr;
};

#endif // lcjtdztyACTIVATOR_H
