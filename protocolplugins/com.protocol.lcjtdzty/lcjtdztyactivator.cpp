#include "lcjtdztyactivator.h"
#include <QtPlugin>
#include <QDebug>

lcjtdztyActivator::lcjtdztyActivator()
{

}

lcjtdztyActivator::~lcjtdztyActivator()
{

}



void lcjtdztyActivator::start(ctkPluginContext *Context)
{
    qDebug() << "lcjtdztyActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new lcjtdztyHandler(m_context);
}

void lcjtdztyActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

