#ifndef ZMZCPTZYCACTIVATOR_H
#define ZMZCPTZYCACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "zmzcptzychandler.h"

class zmzcptzycActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_zmzcptzyc")
#endif
public:
    zmzcptzycActivator();
    ~zmzcptzycActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    zmzcptzycHandler *m_handler = nullptr;
};

#endif // zmzcptzycACTIVATOR_H
