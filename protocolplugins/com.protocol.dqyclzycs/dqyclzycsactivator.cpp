#include "dqyclzycsactivator.h"
#include <QtPlugin>
#include <QDebug>

dqyclzycsActivator::dqyclzycsActivator()
{

}

dqyclzycsActivator::~dqyclzycsActivator()
{

}



void dqyclzycsActivator::start(ctkPluginContext *Context)
{
    qDebug() << "dqyclzycsActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new dqyclzycsHandler(m_context);
}

void dqyclzycsActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

