#include "zmzcptzycactivator.h"
#include <QtPlugin>
#include <QDebug>

zmzcptzycActivator::zmzcptzycActivator()
{

}

zmzcptzycActivator::~zmzcptzycActivator()
{

}



void zmzcptzycActivator::start(ctkPluginContext *Context)
{
    qDebug() << "zmzcptzycActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new zmzcptzycHandler(m_context);
}

void zmzcptzycActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

