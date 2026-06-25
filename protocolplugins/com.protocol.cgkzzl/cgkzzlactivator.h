#ifndef CGKZZLACTIVATOR_H
#define CGKZZLACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "cgkzzlhandler.h"

class cgkzzlActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_cgkzzl")
#endif
public:
    cgkzzlActivator();
    ~cgkzzlActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    cgkzzlHandler *m_handler = nullptr;
};

#endif // cgkzzlACTIVATOR_H
