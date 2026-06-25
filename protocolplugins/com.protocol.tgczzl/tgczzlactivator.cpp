#include "tgczzlactivator.h"
#include <QtPlugin>
#include <QDebug>

tgczzlActivator::tgczzlActivator()
{

}

tgczzlActivator::~tgczzlActivator()
{

}



void tgczzlActivator::start(ctkPluginContext *Context)
{
    qDebug() << "tgczzlActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new tgczzlHandler(m_context);
}

void tgczzlActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

