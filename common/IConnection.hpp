#pragma once
#include <cstdint>

class IConnection
{
    public:
        virtual bool send_( uint8_t* p_aui8Data, uint32_t p_ui32DataLength ) = 0;
        virtual bool recv_( uint8_t* p_aui8Data, uint32_t* p_ui32DataLength ) = 0;
        virtual bool close_() = 0;
        virtual bool isAlive() = 0;
};
