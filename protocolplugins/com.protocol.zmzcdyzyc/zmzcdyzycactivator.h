#ifndef ZMZCDYZYCACTIVATOR_H
#define ZMZCDYZYCACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "zmzcdyzychandler.h"

class zmzcdyzycActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_zmzcdyzyc")
#endif
public:
    zmzcdyzycActivator();
    ~zmzcdyzycActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    zmzcdyzycHandler *m_handler = nullptr;
};

#endif // zmzcdyzycACTIVATOR_H
