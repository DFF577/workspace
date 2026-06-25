#ifndef YXMSACTIVATOR_H
#define YXMSACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "yxmshandler.h"

class yxmsActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_yxms")
#endif
public:
    yxmsActivator();
    ~yxmsActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    yxmsHandler *m_handler = nullptr;
};

#endif // yxmsACTIVATOR_H
