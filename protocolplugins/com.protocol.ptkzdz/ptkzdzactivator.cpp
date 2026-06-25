#include "ptkzdzactivator.h"
#include <QtPlugin>
#include <QDebug>

ptkzdzActivator::ptkzdzActivator()
{

}

ptkzdzActivator::~ptkzdzActivator()
{

}



void ptkzdzActivator::start(ctkPluginContext *Context)
{
    qDebug() << "ptkzdzActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new ptkzdzHandler(m_context);
}

void ptkzdzActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

