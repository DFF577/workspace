#include "rgjcactivator.h"
#include <QtPlugin>
#include <QDebug>

rgjcActivator::rgjcActivator()
{

}

rgjcActivator::~rgjcActivator()
{

}



void rgjcActivator::start(ctkPluginContext *Context)
{
    qDebug() << "rgjcActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new rgjcHandler(m_context);
}

void rgjcActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

