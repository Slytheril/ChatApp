#pragma once
#include <cstdint>

typedef enum
{
    E_OK = 0,
    E_NOT_OK
} Security_ReturnType;

class ISecurity
{
    public:
        virtual Security_ReturnType HashGenerate( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength ) = 0;
        virtual Security_ReturnType Encrypt( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength ) = 0;
        virtual Security_ReturnType Decrypt( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength ) = 0;
        virtual Security_ReturnType SignatureGenerate( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength ) = 0;
        virtual Security_ReturnType SignatureVerify( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength, uint8_t p_ui8ResultVerify ) = 0;
};