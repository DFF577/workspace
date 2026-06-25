#include "zmzcdyzycactivator.h"
#include <QtPlugin>
#include <QDebug>

zmzcdyzycActivator::zmzcdyzycActivator()
{

}

zmzcdyzycActivator::~zmzcdyzycActivator()
{

}



void zmzcdyzycActivator::start(ctkPluginContext *Context)
{
    qDebug() << "zmzcdyzycActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new zmzcdyzycHandler(m_context);
}

void zmzcdyzycActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

