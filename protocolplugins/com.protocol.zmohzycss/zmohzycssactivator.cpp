#include "zmohzycssactivator.h"
#include <QtPlugin>
#include <QDebug>

zmohzycssActivator::zmohzycssActivator()
{

}

zmohzycssActivator::~zmohzycssActivator()
{

}



void zmohzycssActivator::start(ctkPluginContext *Context)
{
    qDebug() << "zmohzycssActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new zmohzycssHandler(m_context);
}

void zmohzycssActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

