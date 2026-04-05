#pragma once
#include <cstdint>
#include "IConnection.hpp"
#include "IThreadable.hpp"
#include "Guard.hpp"
#include <memory>

typedef struct t_Message
{
    uint8_t m_ui8Command;
    uint16_t m_ui16DataLength;
    uint8_t* m_aui8Data; 
} t_Message;

class IMessageCallBack
{
    public:
        virtual void OnMessage(t_Message p_stMsg) = 0;
};

class MsgTranceiver: public IThreadable
{
    public:
        MsgTranceiver( IConnection* p_cMsgConnection ): m_cMsgConnection(p_cMsgConnection) {}

        ~MsgTranceiver()
        {
            stopThread();
            if( m_cMsgConnection )
                m_cMsgConnection->close_();
        }

        MsgTranceiver( const MsgTranceiver& other ) = delete;
        MsgTranceiver& operator=( const MsgTranceiver& other ) = delete;

        MsgTranceiver( MsgTranceiver&& other ) = delete;
        MsgTranceiver& operator=( MsgTranceiver&& other ) = delete;

        bool send( uint8_t p_ui8Command, uint8_t* p_aui8Data, uint16_t p_aui16DataLength )
        {
            uint8_t *l_aui8Data = new uint8_t( p_aui16DataLength + 4u );
            l_aui8Data[0] = p_ui8Command;
            l_aui8Data[1] = (uint8_t)( ( p_aui16DataLength & 0xFF00 ) >> 8 );
            l_aui8Data[2] = (uint8_t)( ( p_aui16DataLength & 0x00FF ) >> 0 );
            if(p_aui16DataLength > 0)
                std::copy( p_aui8Data, p_aui8Data + p_aui16DataLength, &l_aui8Data[3] );

            bool l_bRet = m_cMsgConnection->send_( l_aui8Data, p_aui16DataLength + 3u );
            delete[] l_aui8Data;
            return l_bRet;
        }

        bool recv(t_Message* p_stMsg)
        {
            bool l_bRet = true;
            uint8_t *l_aui8Data = new uint8_t[4096];
            uint32_t l_ui32DataLength;
            if( m_cMsgConnection->recv_( l_aui8Data, &l_ui32DataLength ) )
            {
                if( l_ui32DataLength >= 3u )
                {
                    p_stMsg->m_ui8Command = l_aui8Data[0];
                    p_stMsg->m_ui16DataLength = (((uint16_t)l_aui8Data[1]) << 8 ) | (((uint16_t)l_aui8Data[2]) << 0 );
                    if( ( p_stMsg->m_ui16DataLength + 3u ) == l_ui32DataLength )
                    {
                        std::copy(&l_aui8Data[3u], &l_aui8Data[3u] + p_stMsg->m_ui16DataLength, p_stMsg->m_aui8Data );
                    }
                    else
                    {
                        l_bRet = false;
                    }
                }
                else
                {
                    l_bRet = false;
                }
            }
            else
            {
                l_bRet = false;
            }
            delete[] l_aui8Data;
            return l_bRet;
        }

        bool registerCallBack( IMessageCallBack* p_cMsgCallBack )
        {
            if( p_cMsgCallBack != nullptr )
            {
                m_cMsgCallBack = p_cMsgCallBack;
                startThread();
                return true;
            }
            return false;
        }

        virtual void threadFunction()
        {
            while(1)
            {
                pthread_testcancel();
                t_Message l_stMsg;
                uint8_t *l_aui8Data = new uint8_t[4096];
                l_stMsg.m_aui8Data = l_aui8Data;
                if(recv( &l_stMsg ))
                {
                    m_cMsgCallBack->OnMessage( l_stMsg );
                }
                delete[] l_aui8Data;
            }
        }

        bool unregisterCallBack( IMessageCallBack* p_cMsgCallBack )
        {
            if( p_cMsgCallBack == m_cMsgCallBack )
            {
                p_cMsgCallBack = nullptr;
                stopThread();
                return true;
            }
            return false;
        }
    private:
        IConnection* m_cMsgConnection;
        IMessageCallBack* m_cMsgCallBack;
};