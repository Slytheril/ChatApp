#pragma once
#include <iostream>
#include <vector>
#include "IConnection.hpp"
#include "MsgTransceiver.hpp"
#include <algorithm>

class ConnectionHandler: public IMessageCallBack
{
    public:
        class IConnectionState
        {
            public:
                virtual void enter(std::string p_sUser) = 0;
                virtual bool handle() = 0;
                virtual std::string out() = 0;
                virtual void OnMessage(t_Message p_stMsg) = 0;
                virtual void OnChatServer( std::string p_sUser, std::string p_sData ) = 0;
                IConnectionState( MsgTranceiver* p_oMsgTranceiver ): m_oMsgTranscerver(p_oMsgTranceiver) {}
            protected:
                MsgTranceiver* m_oMsgTranscerver;
                std::string m_sConnectionUserName;
        };

        class LogInState: public IConnectionState
        {
            public:
                LogInState( MsgTranceiver* p_oMsgTranceiver ): IConnectionState(p_oMsgTranceiver) {}
                virtual void enter(std::string p_sUser);
                virtual bool handle();
                virtual std::string out();
                virtual void OnMessage(t_Message p_stMsg);
                virtual void OnChatServer( std::string p_sUser, std::string p_sData );
            private:
                typedef struct st_LoginRequest
                {
                    bool m_bRequest;
                    uint8_t m_ui8LoginRequest;
                    std::string m_sUser;
                    std::string m_sPassword;
                } st_LoginRequest;
                st_LoginRequest m_stLoginRequest;
        };

        class ChatState: public IConnectionState
        {
            public:
                ChatState( MsgTranceiver* p_oMsgTranceiver ): IConnectionState(p_oMsgTranceiver) {}
                virtual void enter(std::string p_sUser);
                virtual bool handle();
                virtual std::string out();
                virtual void OnMessage(t_Message p_stMsg);
                virtual void OnChatServer( std::string p_sUser, std::string p_sData );
            private:
                typedef struct st_ChatRequest
                {
                    bool m_bRequest;
                    std::string m_sUser;
                    std::string m_sData;
                } st_ChatRequest;
                st_ChatRequest m_stChatRequest;
        };

        ConnectionHandler( IConnection* p_oConnection );
        ~ConnectionHandler();
        bool exec();
        void OnMessage(t_Message p_stMsg);
        std::string GetUser();
        void OnChatServer(std::string p_sUser, std::string p_sData);
    private:
        std::string m_sUser;
        static bool ValidateLogin( uint8_t* p_aui8Data, uint16_t p_ui16DataLength );
        static bool ValidateString( uint8_t* p_aui8Data, uint16_t p_ui16DataLength );
        IConnectionState* nextstate();
        typedef struct st_CurrState
        {
            uint8_t m_ui8StateState;
            IConnectionState* m_oCurrentState;
        } st_CurrState;
        MsgTranceiver* m_oMsgTranceiver;
        std::vector<IConnectionState*>  m_aConnectionState;
        st_CurrState m_stCurrState;
        IConnection* m_oConnection;
};