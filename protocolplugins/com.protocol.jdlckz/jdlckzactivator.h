#ifndef JDLCKZACTIVATOR_H
#define JDLCKZACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "jdlckzhandler.h"

class jdlckzActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_jdlckz")
#endif
public:
    jdlckzActivator();
    ~jdlckzActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    jdlckzHandler *m_handler = nullptr;
};

#endif // jdlckzACTIVATOR_H
