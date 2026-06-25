#ifndef RGJCACTIVATOR_H
#define RGJCACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "rgjchandler.h"

class rgjcActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_rgjc")
#endif
public:
    rgjcActivator();
    ~rgjcActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    rgjcHandler *m_handler = nullptr;
};

#endif // rgjcACTIVATOR_H
