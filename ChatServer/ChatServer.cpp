#include "ChatServer.hpp"
#include "ConnectionHandler.hpp"
#include "NetworkFactory.hpp"
#include "Guard.hpp"

void ChatServer::Init()
{
    m_stNewConnection.m_bNewConnection = false;
}

void ChatServer::exec()
{
    IServer* l_oServer = ServerFactory("tcp");
    l_oServer->open_("127.0.0.1");
    l_oServer->registerCallback(this);
    l_oServer->listen_();
    while(1)
    {
        if( m_stNewConnection.m_bNewConnection )
        {
            m_stNewConnection.m_bNewConnection = false;
            ConnectionHandler* l_oPtr = new ConnectionHandler( m_stNewConnection.m_oConnection );
            m_oConnectionHandler.push_back( l_oPtr );
        }
        for (auto it = m_oConnectionHandler.begin(); it != m_oConnectionHandler.end(); )
        {
            // Check the condition on the current element
            if ((*it)->exec())
            {
                // 1. Free the memory (delete the object the pointer points to)
                delete *it; 

                // 2. Remove the pointer from the vector.
                // IMPORTANT: erase() returns a new iterator pointing to the NEXT element.
                // This keeps our loop valid.
                it = m_oConnectionHandler.erase(it);
            }
            else
            {
                // 3. Only move the iterator forward if we DID NOT erase an element.
                // If we erased, 'it' is already pointing to the next item.
                ++it;
            }
        }
    }
    l_oServer->close_();
    delete l_oServer;
}

void ChatServer::onClientConnected( IConnection *p_oConnection )
{
    MutexGuard l_oMutexGuard;
    if(p_oConnection)
    {
        m_stNewConnection.m_bNewConnection = true;
        m_stNewConnection.m_oConnection = p_oConnection;
    }
}

bool ChatServer::gateway( std::string p_sUserDst, std::string p_sUserSrc, std::string p_sData )
{
    bool l_bRet = false;
    std::cout << "gateway - p_sUserDst: " << p_sUserDst << ", p_sUserSrc: " << p_sUserSrc << "\n";
    if( p_sUserDst == std::string("World") )
    {
        l_bRet = true;
        for( auto& l_oElement: m_oConnectionHandler )
        {
            if( l_oElement->GetUser() != p_sUserSrc )
            {
                l_oElement->OnChatServer( "World", p_sData );
                break;
            }
        }
    }
    else
    {
        for( auto& l_oElement: m_oConnectionHandler )
        {
            std::cout << "gateway - l_oElement->GetUser(): " << l_oElement->GetUser() << "\n";
            if(( l_oElement->GetUser() == p_sUserDst ) && (( l_oElement->GetUser() != p_sUserSrc )))
            {
                l_oElement->OnChatServer( p_sUserSrc, p_sData );
                l_bRet = true;
            }
        }
    }
    return l_bRet;
}