#ifndef QTCZSZACTIVATOR_H
#define QTCZSZACTIVATOR_H

#include <QObject>
#include <ctkPluginActivator.h>
#include "qtczszhandler.h"

class qtczszActivator : public QObject, public ctkPluginActivator
{
    Q_OBJECT
    Q_INTERFACES(ctkPluginActivator)

#if (QT_VERSION >= QT_VERSION_CHECK(5,0,0))
    Q_PLUGIN_METADATA(IID "com_protocol_qtczsz")
#endif
public:
    qtczszActivator();
    ~qtczszActivator();

    void start(ctkPluginContext *Context);
    void stop(ctkPluginContext *);

private slots:

private:
    ctkServiceRegistration m_registration;
    ctkPluginContext *m_context = nullptr;
    qtczszHandler *m_handler = nullptr;
};

#endif // qtczszACTIVATOR_H
