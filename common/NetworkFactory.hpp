#pragma once

#include "Tcp.hpp"

IServer* ServerFactory( std::string p_sServerName )
{
    if( p_sServerName == "tcp" )
    {
        TcpServer* l_pTcpServer = new TcpServer();
        return l_pTcpServer;
    }
    else
    {

    }
    return nullptr;
}

IClient* ClientFactory( std::string p_sClientName )
{
    if( p_sClientName == "tcp" )
    {
        TcpClient* l_pTcpClient = new TcpClient();
        return l_pTcpClient;
    }
    else
    {

    }
    return nullptr;
}