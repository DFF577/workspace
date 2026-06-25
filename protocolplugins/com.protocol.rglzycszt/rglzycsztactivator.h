#ifndef RGLZYCSZTACTIVATOR_H
#define RGLZYCSZTACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "rglzycszthandler.h"

class rglzycsztActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_rglzycszt")
#endif
public:
    rglzycsztActivator();
    ~rglzycsztActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    rglzycsztHandler *m_handler = nullptr;
};

#endif // rglzycsztACTIVATOR_H
