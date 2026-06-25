#ifndef MBYBGJXXACTIVATOR_H
#define MBYBGJXXACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "mbybgjxxhandler.h"

class mbybgjxxActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_mbybgjxx")
#endif
public:
    mbybgjxxActivator();
    ~mbybgjxxActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    mbybgjxxHandler *m_handler = nullptr;
};

#endif // mbybgjxxACTIVATOR_H
