#include "cgkzzlactivator.h"
#include <QtPlugin>
#include <QDebug>

cgkzzlActivator::cgkzzlActivator()
{

}

cgkzzlActivator::~cgkzzlActivator()
{

}



void cgkzzlActivator::start(ctkPluginContext *Context)
{
    qDebug() << "cgkzzlActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new cgkzzlHandler(m_context);
}

void cgkzzlActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

