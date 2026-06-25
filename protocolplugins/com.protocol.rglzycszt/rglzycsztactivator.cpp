#include "rglzycsztactivator.h"
#include <QtPlugin>
#include <QDebug>

rglzycsztActivator::rglzycsztActivator()
{

}

rglzycsztActivator::~rglzycsztActivator()
{

}



void rglzycsztActivator::start(ctkPluginContext *Context)
{
    qDebug() << "rglzycsztActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new rglzycsztHandler(m_context);
}

void rglzycsztActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

