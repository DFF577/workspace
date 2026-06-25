#ifndef AXPZYCSSJACTIVATOR_H
#define AXPZYCSSJACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "axpzycssjhandler.h"

class axpzycssjActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_axpzycssj")
#endif
public:
    axpzycssjActivator();
    ~axpzycssjActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    axpzycssjHandler *m_handler = nullptr;
};

#endif // axpzycssjACTIVATOR_H
