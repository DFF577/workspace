#include "qtczszactivator.h"
#include <QtPlugin>
#include <QDebug>

qtczszActivator::qtczszActivator()
{

}

qtczszActivator::~qtczszActivator()
{

}



void qtczszActivator::start(ctkPluginContext *Context)
{
    qDebug() << "qtczszActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new qtczszHandler(m_context);
}

void qtczszActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

