#include "ConnectionHandler.hpp"
#include "Guard.hpp"
#include "LoginSystem.hpp"
#include "ChatServer.hpp"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

void ConnectionHandler::LogInState::enter(std::string p_sUser)
{
    m_stLoginRequest.m_bRequest = false;
    m_sConnectionUserName = p_sUser;
}

bool ConnectionHandler::LogInState::handle()
{
    if( m_stLoginRequest.m_bRequest == true )
    {
        m_stLoginRequest.m_bRequest = false;
        if( m_stLoginRequest.m_ui8LoginRequest == 0x00 )
        {
            if( LoginSystem::getInstance().Login( m_stLoginRequest.m_sUser, m_stLoginRequest.m_sPassword ) )
            {
                uint8_t l_ui8Result[1] = {0};
                m_oMsgTranscerver->send( 0x01, l_ui8Result, 1 );
                m_sConnectionUserName = m_stLoginRequest.m_sUser;
                return true;
            }
            else
            {
                uint8_t l_ui8Result[1] = {1}; // wrong user/password
                m_oMsgTranscerver->send( 0x01, l_ui8Result, 1 );
            }
        }
        else
        {
            if( LoginSystem::getInstance().Register( m_stLoginRequest.m_sUser, m_stLoginRequest.m_sPassword ) )
            {
                uint8_t l_ui8Result[1] = {0};
                m_oMsgTranscerver->send( 0x01, l_ui8Result, 1 );
                m_sConnectionUserName = m_stLoginRequest.m_sUser;
                return true;
            }
            else
            {
                uint8_t l_ui8Result[1] = {1}; // wrong user/password
                m_oMsgTranscerver->send( 0x01, l_ui8Result, 1 );
            }
        }
    }
    return false;
}

std::string ConnectionHandler::LogInState::out()
{
    return m_sConnectionUserName;
}

void ConnectionHandler::LogInState::OnMessage(t_Message p_stMsg)
{
    if( p_stMsg.m_ui8Command == 0x01 )
    {
        if( p_stMsg.m_ui16DataLength > 1 )
        {
            if( ValidateLogin(&p_stMsg.m_aui8Data[1], p_stMsg.m_ui16DataLength - 1 ) )
            {
                m_stLoginRequest.m_bRequest = true;
                m_stLoginRequest.m_ui8LoginRequest = p_stMsg.m_aui8Data[0];
                char* l_pUser = (char *)(&p_stMsg.m_aui8Data[1]);
                char* l_pPassword = (char *)(&p_stMsg.m_aui8Data[1]) + strlen(l_pUser) + 1;
                m_stLoginRequest.m_sUser = std::string(l_pUser);
                m_stLoginRequest.m_sPassword = std::string(l_pPassword);
                std::cout << "m_stLoginRequest.m_sUser: " << m_stLoginRequest.m_sUser << ", m_stLoginRequest.m_sPassword: " << m_stLoginRequest.m_sPassword << "\n";
            }
            else
            {
                uint8_t l_ui8Data[1] = { 0x04 }; //Wrong format
                m_oMsgTranscerver->send( p_stMsg.m_ui8Command, l_ui8Data, 1u );
            }
        }
        else
        {
            uint8_t l_ui8Data[1] = { 0x04 }; //Wrong format
            m_oMsgTranscerver->send( p_stMsg.m_ui8Command, l_ui8Data, 1u );
        }
    }
    else
    {
        uint8_t l_ui8Data[2] = { 0x03, 0x00 }; //Wrong state - current state is Login
        m_oMsgTranscerver->send( p_stMsg.m_ui8Command, l_ui8Data, 2u );
    }
}

void ConnectionHandler::LogInState::OnChatServer(std::string p_sUser, std::string p_sData)
{
    //donothing
}

void ConnectionHandler::ChatState::enter(std::string p_sUser)
{
    m_stChatRequest.m_bRequest = false;
    m_sConnectionUserName = p_sUser;
}

bool ConnectionHandler::ChatState::handle()
{
    if( m_stChatRequest.m_bRequest )
    {
        m_stChatRequest.m_bRequest = false;
        std::cout << "m_stChatRequest.m_sUser: " << m_stChatRequest.m_sUser << "\n";
        if( (LoginSystem::getInstance().CheckUser( m_stChatRequest.m_sUser )) || (m_stChatRequest.m_sUser == std::string("World")) )
        {
            if( m_stChatRequest.m_sUser != m_sConnectionUserName )
            {
                if( ChatServer::getInstance().gateway( m_stChatRequest.m_sUser, m_sConnectionUserName, m_stChatRequest.m_sData ) )
                {
                    uint8_t l_ui8Data[1] = { 0x00 }; //OK
                    m_oMsgTranscerver->send( 3, l_ui8Data, 1u );
                }
                else
                {
                    uint8_t l_ui8Data[1] = { 0x01 }; //not online
                    m_oMsgTranscerver->send( 3, l_ui8Data, 1u );
                }
            }
        }
        else
        {
            uint8_t l_ui8Data[1] = { 0x02 }; //not exist
            m_oMsgTranscerver->send( 3, l_ui8Data, 1u );
        }
    }
    return false;
}

std::string ConnectionHandler::ChatState::out()
{
    return m_sConnectionUserName;
}

void ConnectionHandler::ChatState::OnChatServer(std::string p_sUser, std::string p_sData)
{
    const char* l_pcUserSrc = p_sUser.c_str();
    const char* l_pcData = p_sData.c_str();
    uint8_t* l_aui8Data = new uint8_t[strlen(l_pcUserSrc) + strlen(l_pcData) + 2];
    std::copy( l_pcUserSrc, l_pcUserSrc + strlen(l_pcUserSrc) + 1, l_aui8Data );
    std::copy( l_pcData, l_pcData + strlen(l_pcData) + 1, l_aui8Data + strlen(l_pcUserSrc) + 1 );
    m_oMsgTranscerver->send( 0x04u, l_aui8Data, strlen(l_pcUserSrc) + strlen(l_pcData) + 2 );
    delete[] l_aui8Data;
}

void ConnectionHandler::ChatState::OnMessage(t_Message p_stMsg)
{
    std::cout << "ChatState::OnMessage\n";
    if( p_stMsg.m_ui8Command == 0x03 )
    {
        if( p_stMsg.m_ui16DataLength > 0 )
        {
            if( ValidateLogin(p_stMsg.m_aui8Data, p_stMsg.m_ui16DataLength ) )
            {
                m_stChatRequest.m_bRequest = true;
                char* l_pUser = (char *)(p_stMsg.m_aui8Data);
                char* l_pData = (char *)(p_stMsg.m_aui8Data) + strlen(l_pUser) + 1;
                m_stChatRequest.m_sUser = std::string(l_pUser);
                m_stChatRequest.m_sData = std::string(l_pData);
            }
            else
            {
                uint8_t l_ui8Data[1] = { 0x04 }; //Wrong format
                m_oMsgTranscerver->send( p_stMsg.m_ui8Command, l_ui8Data, 1u );
            }
        }
        else
        {
            uint8_t l_ui8Data[1] = { 0x04 }; //Wrong format
            m_oMsgTranscerver->send( p_stMsg.m_ui8Command, l_ui8Data, 1u );
        }
    }
    else
    {
        uint8_t l_ui8Data[2] = { 0x03, 0x01 }; //Wrong state - current state is chat
        m_oMsgTranscerver->send( p_stMsg.m_ui8Command, l_ui8Data, 3u );
    }
}


ConnectionHandler::ConnectionHandler( IConnection* p_oConnection )
{
    m_oConnection = p_oConnection;
    m_oMsgTranceiver = new MsgTranceiver(p_oConnection);
    m_oMsgTranceiver->registerCallBack(this);
    LogInState* l_LogInStatePtr = new LogInState( m_oMsgTranceiver );
    m_aConnectionState.push_back(l_LogInStatePtr);
    ChatState* l_ChatStatePtr = new ChatState( m_oMsgTranceiver );
    m_aConnectionState.push_back(l_ChatStatePtr);
    m_stCurrState.m_oCurrentState = l_LogInStatePtr;
    m_stCurrState.m_ui8StateState = 0;
    m_sUser = "Unknown";
}

ConnectionHandler::~ConnectionHandler()
{
    delete m_oMsgTranceiver;
    delete m_oConnection;
    for( auto& l_oElement: m_aConnectionState )
    {
        delete l_oElement;
    }
}

bool ConnectionHandler::exec()
{
    if( m_stCurrState.m_ui8StateState == 0 )
    {
        m_stCurrState.m_oCurrentState->enter(m_sUser);
        m_stCurrState.m_ui8StateState = 1;
    }
    if(m_stCurrState.m_oCurrentState->handle())
    {
        m_sUser = m_stCurrState.m_oCurrentState->out();
        m_stCurrState.m_oCurrentState = nextstate();
        if( m_stCurrState.m_oCurrentState == nullptr )
            return true;
        m_stCurrState.m_ui8StateState = 0;
    }
    return false;
}

ConnectionHandler::IConnectionState* ConnectionHandler::nextstate()
{
    auto it = std::find( m_aConnectionState.begin(), m_aConnectionState.end(), m_stCurrState.m_oCurrentState );
    if (it != m_aConnectionState.end() && std::next(it) != m_aConnectionState.end()) {
        return *std::next(it);
    }
    else
    {
        return nullptr;
    }
}

void ConnectionHandler::OnMessage(t_Message p_stMsg)
{
    MutexGuard l_oMutexGuard;
    std::cout << "ConnectionHandler::OnMessage\n";
    m_stCurrState.m_oCurrentState->OnMessage( p_stMsg );
}

std::string ConnectionHandler::GetUser()
{
    return m_sUser;
}

void ConnectionHandler::OnChatServer(std::string p_sUser, std::string p_sData)
{
    m_stCurrState.m_oCurrentState->OnChatServer(p_sUser, p_sData);
}

bool ConnectionHandler::ValidateLogin( uint8_t* p_aui8Data, uint16_t p_ui16DataLength )
{
    uint16_t l_ui16FirstPosition = 0;
    while( (l_ui16FirstPosition < p_ui16DataLength) && (p_aui8Data[ l_ui16FirstPosition ] != '\0') )
    {
        l_ui16FirstPosition++;
    }

    if( (l_ui16FirstPosition == p_ui16DataLength) || (l_ui16FirstPosition == 0) )
        return false;
    
    uint16_t l_ui16SecondPosition = l_ui16FirstPosition + 1;
    while( (l_ui16SecondPosition < p_ui16DataLength) && (p_aui8Data[ l_ui16SecondPosition ] != '\0') )
    {
        l_ui16SecondPosition++;
    }

    if( (l_ui16SecondPosition == p_ui16DataLength) || (l_ui16SecondPosition == (l_ui16FirstPosition + 1)) )
        return false;
    
    return true;
}

bool ConnectionHandler::ValidateString( uint8_t* p_aui8Data, uint16_t p_ui16DataLength )
{
    uint16_t l_ui16FirstPosition = 0;
    while( (l_ui16FirstPosition < p_ui16DataLength) && (p_aui8Data[ l_ui16FirstPosition ] != '\0') )
    {
        l_ui16FirstPosition++;
    }

    if( (l_ui16FirstPosition == p_ui16DataLength) || (l_ui16FirstPosition == 0) )
        return false;
    return true;
}