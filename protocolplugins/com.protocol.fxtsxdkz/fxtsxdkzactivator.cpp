#include "fxtsxdkzactivator.h"
#include <QtPlugin>
#include <QDebug>

fxtsxdkzActivator::fxtsxdkzActivator()
{

}

fxtsxdkzActivator::~fxtsxdkzActivator()
{

}



void fxtsxdkzActivator::start(ctkPluginContext *Context)
{
    qDebug() << "fxtsxdkzActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new fxtsxdkzHandler(m_context);
}

void fxtsxdkzActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

