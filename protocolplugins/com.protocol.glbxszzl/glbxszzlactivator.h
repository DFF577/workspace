#ifndef GLBXSZZLACTIVATOR_H
#define GLBXSZZLACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "glbxszzlhandler.h"

class glbxszzlActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_glbxszzl")
#endif
public:
    glbxszzlActivator();
    ~glbxszzlActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    glbxszzlHandler *m_handler = nullptr;
};

#endif // glbxszzlACTIVATOR_H
