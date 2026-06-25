#include "t1activator.h"
#include <QtPlugin>
#include <QDebug>

t1Activator::t1Activator()
{

}

t1Activator::~t1Activator()
{

}



void t1Activator::start(ctkPluginContext *Context)
{
    qDebug() << "t1Activator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new t1Handler(m_context);
}

void t1Activator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

