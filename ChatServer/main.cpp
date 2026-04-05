#include "ChatServer.hpp"

int main( void )
{
    ChatServer& l_oChatServer = ChatServer::getInstance();
    l_oChatServer.exec();
}