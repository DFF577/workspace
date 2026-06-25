#include "axpzycssjactivator.h"
#include <QtPlugin>
#include <QDebug>

axpzycssjActivator::axpzycssjActivator()
{

}

axpzycssjActivator::~axpzycssjActivator()
{

}



void axpzycssjActivator::start(ctkPluginContext *Context)
{
    qDebug() << "axpzycssjActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new axpzycssjHandler(m_context);
}

void axpzycssjActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

