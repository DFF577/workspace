#ifndef FXTSXDKZACTIVATOR_H
#define FXTSXDKZACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "fxtsxdkzhandler.h"

class fxtsxdkzActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_fxtsxdkz")
#endif
public:
    fxtsxdkzActivator();
    ~fxtsxdkzActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    fxtsxdkzHandler *m_handler = nullptr;
};

#endif // fxtsxdkzACTIVATOR_H
