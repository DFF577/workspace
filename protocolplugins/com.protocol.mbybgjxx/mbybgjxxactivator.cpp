#include "mbybgjxxactivator.h"
#include <QtPlugin>
#include <QDebug>

mbybgjxxActivator::mbybgjxxActivator()
{

}

mbybgjxxActivator::~mbybgjxxActivator()
{

}



void mbybgjxxActivator::start(ctkPluginContext *Context)
{
    qDebug() << "mbybgjxxActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new mbybgjxxHandler(m_context);
}

void mbybgjxxActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

