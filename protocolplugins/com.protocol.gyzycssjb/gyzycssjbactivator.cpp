#include "gyzycssjbactivator.h"
#include <QtPlugin>
#include <QDebug>

gyzycssjbActivator::gyzycssjbActivator()
{

}

gyzycssjbActivator::~gyzycssjbActivator()
{

}



void gyzycssjbActivator::start(ctkPluginContext *Context)
{
    qDebug() << "gyzycssjbActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new gyzycssjbHandler(m_context);
}

void gyzycssjbActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

