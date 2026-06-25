#include "mbybgjsjbactivator.h"
#include <QtPlugin>
#include <QDebug>

mbybgjsjbActivator::mbybgjsjbActivator()
{

}

mbybgjsjbActivator::~mbybgjsjbActivator()
{

}



void mbybgjsjbActivator::start(ctkPluginContext *Context)
{
    qDebug() << "mbybgjsjbActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new mbybgjsjbHandler(m_context);
}

void mbybgjsjbActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

