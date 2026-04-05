#include "ChatClient.hpp"
#include "NetworkFactory.hpp"
#include <algorithm>

std::string ChatClient::m_sUser = "Unknown";

void ChatClient::Init()
{
    m_sUser = "Unknown";
}

ChatClient::IClientState* ChatClient::nextstate()
{
    auto it = std::find( m_aClientState.begin(), m_aClientState.end(), m_stCurrState.m_oCurrentState );
    if (it != m_aClientState.end() && std::next(it) != m_aClientState.end()) {
        return *std::next(it);
    }
    else
    {
        return nullptr;
    }
}

ChatClient::~ChatClient()
{

}

void ChatClient::exec()
{
    IClient* l_oClient = ClientFactory( "tcp" );
    IConnection* l_oConnection = nullptr;
    do
    {
        l_oConnection = l_oClient->connect_( "127.0.0.1" );
    } while (l_oConnection == nullptr);
    m_oMsgTransceiver = new MsgTranceiver( l_oConnection );
    m_oMsgTransceiver->registerCallBack(this);
    IClientState* l_oLoginState = new LogInState( m_oMsgTransceiver );
    m_aClientState.push_back( l_oLoginState );
    IClientState* l_oChatState = new ChatState( m_oMsgTransceiver );
    m_aClientState.push_back( l_oChatState );
    m_stCurrState.m_oCurrentState = l_oLoginState;
    while(m_stCurrState.m_oCurrentState != nullptr)
    {
        if( m_stCurrState.m_ui8StateState == 0 )
        {
            m_stCurrState.m_oCurrentState->enter();
            m_stCurrState.m_ui8StateState = 1;
        }
        if(m_stCurrState.m_oCurrentState->handle())
        {
            m_stCurrState.m_oCurrentState->out();
            m_stCurrState.m_oCurrentState = nextstate();
            m_stCurrState.m_ui8StateState = 0;
        }
    }

    delete m_oMsgTransceiver;
    delete l_oConnection;
    for( auto& l_oElement: m_aClientState )
    {
        delete l_oElement;
    }
}

void ChatClient::OnMessage(t_Message p_stMsg)
{
    MutexGuard l_oMutexGuard;
    if(m_stCurrState.m_oCurrentState != nullptr)
    {
        m_stCurrState.m_oCurrentState->OnMessage(p_stMsg);
    }
}

void ChatClient::LogInState::enter()
{
    m_stLoginRequest.m_ui8RequestState = 0;
}

bool ChatClient::LogInState::handle()
{
    if( m_stLoginRequest.m_ui8RequestState == 0 )
    {
        std::string l_sUser;
        std::string l_sPassword;
        int l_ui8LoginType;
        std::cout << "[0] Login / [1] Sign Up : \n";
        std::cin >> l_ui8LoginType;
        if ((l_ui8LoginType != 1 ) && ( l_ui8LoginType != 0 ))
        {
            std::cout << "[ERROR] Wrong type of Login/SignUp\n";
            return false;
        }

        std::cout << "Username: \n";
        std::cin >> l_sUser;
        std::cout << "Password: \n";
        std::cin >> l_sPassword;
        if ( (l_sUser == std::string("")) || (l_sPassword == std::string("")) )
        {
            std::cout << "[ERROR] Username / Password invalid\n";
            return false;
        }
        m_sUser = l_sUser;

        const char* l_pcUserSrc = l_sUser.c_str();
        const char* l_pcData = l_sPassword.c_str();
        uint8_t* l_aui8Data = new uint8_t[strlen(l_pcUserSrc) + strlen(l_pcData) + 3];
        l_aui8Data[0] = l_ui8LoginType;
        std::copy( l_pcUserSrc, l_pcUserSrc + strlen(l_pcUserSrc) + 1, l_aui8Data + 1 );
        std::copy( l_pcData, l_pcData + strlen(l_pcData) + 1, l_aui8Data + strlen(l_pcUserSrc) + 2 );
        m_oMsgTranscerver->send( 0x01u, l_aui8Data, strlen(l_pcUserSrc) + strlen(l_pcData) + 3 );
        delete[] l_aui8Data;

        m_stLoginRequest.m_ui8RequestState = 1;
    }
    else if( m_stLoginRequest.m_ui8RequestState == 1 )
    {
    }
    else if( m_stLoginRequest.m_ui8RequestState == 2 )
    {
        m_stLoginRequest.m_ui8RequestState = 0;
        if( m_stLoginRequest.m_ui8ResponseCode == 0 )
        {
            std::cout << "[OK] Login/SignUp Successfully\n";
            return true;
        }
        else if( m_stLoginRequest.m_ui8ResponseCode == 1 )
        {
            std::cout << "[ERROR] Wrong user/password\n";
        }
        else if( m_stLoginRequest.m_ui8ResponseCode == 2 )
        {
            std::cout << "[OK] already signup\n";
            return true;
        }
        else if( m_stLoginRequest.m_ui8ResponseCode == 3 )
        {
            std::cout << "[ERROR] Wrong state\n";
        }
        else if( m_stLoginRequest.m_ui8ResponseCode == 4 )
        {
            std::cout << "[ERROR] Wrong format\n";
        }
    }
    return false;
}

void ChatClient::LogInState::out()
{

}

void ChatClient::LogInState::OnMessage(t_Message p_stMsg)
{
    std::cout << "LogInState::OnMessage\n";
    if(( p_stMsg.m_ui8Command == 0x01 ) && (p_stMsg.m_ui16DataLength == 1) )
    {
        m_stLoginRequest.m_ui8ResponseCode = p_stMsg.m_aui8Data[0];
        m_stLoginRequest.m_ui8RequestState = 2;
    }
    else
    {
        //donothing
    }
}

void ChatClient::ChatState::enter()
{
    m_stChatRequest.m_ui8ChatState = 0;
    m_stChatRequest.m_sUser = "Unknown";
    m_stChatRequest.m_ui8ResponseCode = 0;
}

bool ChatClient::ChatState::handle()
{
    if( m_stChatRequest.m_ui8ChatState == 0 )
    {
        std::cout << "User to chat: ";
        std::cin >> m_stChatRequest.m_sUserTemp;
        if(m_stChatRequest.m_sUserTemp == std::string(""))
        {
            std::cout << "[ERROR] User invalid\n";
            return false;
        }
        std::cout << "Chat: ";
        std::string l_sData;
        std::cin >> l_sData;

        const char* l_pcUserSrc = m_stChatRequest.m_sUserTemp.c_str();
        const char* l_pcData = l_sData.c_str();
        uint8_t* l_aui8Data = new uint8_t[strlen(l_pcUserSrc) + strlen(l_pcData) + 2];
        std::copy( l_pcUserSrc, l_pcUserSrc + strlen(l_pcUserSrc) + 1, l_aui8Data );
        std::copy( l_pcData, l_pcData + strlen(l_pcData) + 1, l_aui8Data + strlen(l_pcUserSrc) + 1 );
        m_oMsgTranscerver->send( 0x03u, l_aui8Data, strlen(l_pcUserSrc) + strlen(l_pcData) + 2 );
        delete[] l_aui8Data;

        m_stChatRequest.m_ui8ChatState = 1;
    }
    else if( m_stChatRequest.m_ui8ChatState == 1 )
    {
        if( m_stChatRequest.m_ui8ResponseFlag == 1 )
        {
            m_stChatRequest.m_ui8ResponseFlag = 0;
            if(m_stChatRequest.m_ui8ResponseCode == 1)
            {
                std::cout << "[ERROR] User not online\n";
                m_stChatRequest.m_sUser = "Unknown";
                m_stChatRequest.m_ui8ChatState = 0;
                return false;
            }
            else if(m_stChatRequest.m_ui8ResponseCode == 2)
            {
                std::cout << "[ERROR] User not exist\n";
                m_stChatRequest.m_sUser = "Unknown";
                m_stChatRequest.m_ui8ChatState = 0;
                return false;
            }
            else if(m_stChatRequest.m_ui8ResponseCode == 0)
            {
                m_stChatRequest.m_sUser = m_stChatRequest.m_sUserTemp;
            }
        }

        if( m_stChatRequest.m_sUser != std::string("Unknown") )
        {
            // std::cout << "Chat: ";
            std::string l_sData;
            // std::cin >> l_sData;
            std::getline(std::cin, l_sData);

            const char* l_pcUserSrc = m_stChatRequest.m_sUser.c_str();
            const char* l_pcData = l_sData.c_str();
            uint8_t* l_aui8Data = new uint8_t[strlen(l_pcUserSrc) + strlen(l_pcData) + 2];
            std::copy( l_pcUserSrc, l_pcUserSrc + strlen(l_pcUserSrc) + 1, l_aui8Data );
            std::copy( l_pcData, l_pcData + strlen(l_pcData) + 1, l_aui8Data + strlen(l_pcUserSrc) + 1 );
            m_oMsgTranscerver->send( 0x03u, l_aui8Data, strlen(l_pcUserSrc) + strlen(l_pcData) + 2 );
            delete[] l_aui8Data;
        }
    }
    return false;
}

void ChatClient::ChatState::out()
{

}

void ChatClient::ChatState::OnMessage(t_Message p_stMsg)
{
    if(( p_stMsg.m_ui8Command == 0x03 ) && (p_stMsg.m_ui16DataLength == 1) )
    {
        m_stChatRequest.m_ui8ResponseCode = p_stMsg.m_aui8Data[0];
        m_stChatRequest.m_ui8ResponseFlag = 1;
    }
    else if(  p_stMsg.m_ui8Command == 0x04 )
    {
        if( ValidateMessage(p_stMsg.m_aui8Data, p_stMsg.m_ui16DataLength) )
        {
            char* l_pUser = (char *)(p_stMsg.m_aui8Data);
            char* l_pData = (char *)(p_stMsg.m_aui8Data) + strlen(l_pUser) + 1;
            if( std::string(l_pUser) == m_stChatRequest.m_sUser )
            {
                std::cout << "[" << std::string(l_pUser) << "]: " << std::string(l_pData) << "\n";
            }
            else if( std::string(l_pUser) == std::string("World") )
            {
                std::cout << "[" << std::string(l_pUser) << "]: " << std::string(l_pData) << "\n";
            }
        }
    }
}

bool ChatClient::ValidateMessage( uint8_t* p_aui8Data, uint16_t p_ui16DataLength )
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