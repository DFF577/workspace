#include "yxmsactivator.h"
#include <QtPlugin>
#include <QDebug>

yxmsActivator::yxmsActivator()
{

}

yxmsActivator::~yxmsActivator()
{

}



void yxmsActivator::start(ctkPluginContext *Context)
{
    qDebug() << "yxmsActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new yxmsHandler(m_context);
}

void yxmsActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

