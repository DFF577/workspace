#include "jdlckzactivator.h"
#include <QtPlugin>
#include <QDebug>

jdlckzActivator::jdlckzActivator()
{

}

jdlckzActivator::~jdlckzActivator()
{

}



void jdlckzActivator::start(ctkPluginContext *Context)
{
    qDebug() << "jdlckzActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new jdlckzHandler(m_context);
}

void jdlckzActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

