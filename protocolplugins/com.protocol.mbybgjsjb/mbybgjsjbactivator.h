#ifndef MBYBGJSJBACTIVATOR_H
#define MBYBGJSJBACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "mbybgjsjbhandler.h"

class mbybgjsjbActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_mbybgjsjb")
#endif
public:
    mbybgjsjbActivator();
    ~mbybgjsjbActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    mbybgjsjbHandler *m_handler = nullptr;
};

#endif // mbybgjsjbACTIVATOR_H
