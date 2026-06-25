#ifndef PTKZDZACTIVATOR_H
#define PTKZDZACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "ptkzdzhandler.h"

class ptkzdzActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_ptkzdz")
#endif
public:
    ptkzdzActivator();
    ~ptkzdzActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    ptkzdzHandler *m_handler = nullptr;
};

#endif // ptkzdzACTIVATOR_H
