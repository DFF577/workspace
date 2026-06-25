#include "xlctzactivator.h"
#include <QtPlugin>
#include <QDebug>

xlctzActivator::xlctzActivator()
{

}

xlctzActivator::~xlctzActivator()
{

}



void xlctzActivator::start(ctkPluginContext *Context)
{
    qDebug() << "xlctzActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new xlctzHandler(m_context);
}

void xlctzActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

