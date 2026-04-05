#include "ChatClient.hpp"

int main( void )
{
    ChatClient& l_oChatClient = ChatClient::getInstance();
    l_oChatClient.exec();
}