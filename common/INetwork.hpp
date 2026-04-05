#pragma once

#include "IConnection.hpp"
#include <iostream>

class IServerCallback
{
    public:
        virtual void onClientConnected( IConnection *p_oConnection ) = 0;
};

class IServer
{
    public:
        virtual void open_( std::string p_sName ) = 0;
        virtual void close_() = 0;
        virtual void listen_() = 0;
        virtual void registerCallback( IServerCallback* p_oCallback ) = 0 ;
};

class IClient
{
    public:
        virtual IConnection* connect_( std::string p_sName ) = 0;
};