#pragma once
#include "ISingleton.hpp"
#include "INetwork.hpp"
#include "ConnectionHandler.hpp"
#include <vector>

class ChatServer: INHERIT(ChatServer), public IServerCallback
{
    IMPLEMENT(ChatServer)
    public:
        ChatServer(){}
        void exec();
        virtual void onClientConnected( IConnection *p_oConnection );
        bool gateway( std::string p_sUserDst, std::string p_sUserSrc, std::string p_sData );
    private:
        typedef struct st_ConnectionInfor
        {
            bool m_bNewConnection;
            IConnection* m_oConnection;
        } st_ConnectionInfor;
        st_ConnectionInfor m_stNewConnection;
        std::vector<ConnectionHandler*> m_oConnectionHandler; 
};