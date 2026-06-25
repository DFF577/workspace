#ifndef TGCZZLACTIVATOR_H
#define TGCZZLACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "tgczzlhandler.h"

class tgczzlActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_tgczzl")
#endif
public:
    tgczzlActivator();
    ~tgczzlActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    tgczzlHandler *m_handler = nullptr;
};

#endif // tgczzlACTIVATOR_H
