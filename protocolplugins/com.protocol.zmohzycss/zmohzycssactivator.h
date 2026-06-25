#ifndef ZMOHZYCSSACTIVATOR_H
#define ZMOHZYCSSACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "zmohzycsshandler.h"

class zmohzycssActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_zmohzycss")
#endif
public:
    zmohzycssActivator();
    ~zmohzycssActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    zmohzycssHandler *m_handler = nullptr;
};

#endif // zmohzycssACTIVATOR_H
