#include "glbxszzlactivator.h"
#include <QtPlugin>
#include <QDebug>

glbxszzlActivator::glbxszzlActivator()
{

}

glbxszzlActivator::~glbxszzlActivator()
{

}



void glbxszzlActivator::start(ctkPluginContext *Context)
{
    qDebug() << "glbxszzlActivator start";
    m_context = Context;
    if(m_handler == nullptr)
        m_handler = new glbxszzlHandler(m_context);
}

void glbxszzlActivator::stop(ctkPluginContext* /*Context*/)
{
    if(m_handler != nullptr)
    {
        delete m_handler;
        m_handler = nullptr;
    }
}

