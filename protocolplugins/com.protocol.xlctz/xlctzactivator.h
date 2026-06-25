#ifndef XLCTZACTIVATOR_H
#define XLCTZACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "xlctzhandler.h"

class xlctzActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_xlctz")
#endif
public:
    xlctzActivator();
    ~xlctzActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    xlctzHandler *m_handler = nullptr;
};

#endif // xlctzACTIVATOR_H
