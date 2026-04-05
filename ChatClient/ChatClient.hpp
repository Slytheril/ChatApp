#pragma once
#include "ISingleton.hpp"
#include "INetwork.hpp"
#include "MsgTransceiver.hpp"
#include <vector>

class ChatClient: INHERIT(ChatClient), public IMessageCallBack
{
    IMPLEMENT(ChatClient)
    public:
        ChatClient(){}
        ~ChatClient();
        void exec();
        virtual void OnMessage(t_Message p_stMsg);

        class IClientState
        {
            public:
                virtual void enter() = 0;
                virtual bool handle() = 0;
                virtual void out() = 0;
                virtual void OnMessage(t_Message p_stMsg) = 0;
                IClientState( MsgTranceiver* p_oMsgTranceiver ): m_oMsgTranscerver(p_oMsgTranceiver) {}
            protected:
                MsgTranceiver* m_oMsgTranscerver;
        };
        class LogInState: public IClientState
        {
            public:
                LogInState( MsgTranceiver* p_oMsgTranceiver ): IClientState(p_oMsgTranceiver) {}
                virtual void enter();
                virtual bool handle();
                virtual void out();
                virtual void OnMessage(t_Message p_stMsg);
            private:
                typedef struct st_LoginRequest
                {
                    uint8_t m_ui8RequestState;
                    uint8_t m_ui8ResponseCode;
                } st_LoginRequest;
                st_LoginRequest m_stLoginRequest;
        };
        class ChatState: public IClientState
        {
            public:
                ChatState( MsgTranceiver* p_oMsgTranceiver ): IClientState(p_oMsgTranceiver) {}
                virtual void enter();
                virtual bool handle();
                virtual void out();
                virtual void OnMessage(t_Message p_stMsg);
            private:
                typedef struct st_LoginRequest
                {
                    uint8_t m_ui8ChatState;
                    uint8_t m_ui8ResponseFlag;
                    uint8_t m_ui8ResponseCode;
                    std::string m_sUser;
                    std::string m_sUserTemp;
                } st_LoginRequest;
                st_LoginRequest m_stChatRequest;
        };
    private:
        static bool ValidateMessage( uint8_t* p_aui8Data, uint16_t p_ui16DataLength );
        static std::string m_sUser;
        IClientState* nextstate();
        std::vector<IClientState*> m_aClientState;
        MsgTranceiver* m_oMsgTransceiver;

        typedef struct st_CurrState
        {
            uint8_t m_ui8StateState;
            IClientState* m_oCurrentState;
        } st_CurrState;

        st_CurrState m_stCurrState;
};