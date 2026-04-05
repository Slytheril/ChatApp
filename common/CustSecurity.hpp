#pragma once

#include "ISecurity.hpp"
#include <openssl/sha.h>
#include <cstdint>
#include <algorithm>
#include <openssl/evp.h>
#include <openssl/err.h>

class ChatSecurity: public ISecurity
{
    public:
        virtual Security_ReturnType HashGenerate( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength )
        {
            uint8_t tempResult[SHA256_DIGEST_LENGTH];

            SHA256(p_pui8Data, p_ui32dataLength, tempResult);

            uint32_t copySize = std::min(p_ui32ResultLength, (uint32_t)SHA256_DIGEST_LENGTH);
            std::copy(tempResult, tempResult + copySize, p_ui8Result);
            return E_OK;
        }

        virtual Security_ReturnType Encrypt( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength )
        {
            unsigned char key[32];
            unsigned char iv[16];
            std::fill(key, key + 32, 0xFF);
            std::fill(iv, iv + 16, 0x00);

            EVP_CIPHER_CTX *ctx;
            int len;
            int ciphertext_len;

            // Create and initialize the context
            if(!(ctx = EVP_CIPHER_CTX_new())) return E_NOT_OK;

            // Initialize the encryption operation with AES-256-CBC
            if(1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) {
                EVP_CIPHER_CTX_free(ctx);
                return E_NOT_OK;
            }

            // Provide the message to be encrypted, and obtain the encrypted output.
            // EVP_EncryptUpdate handles the bulk of the data.
            if(1 != EVP_EncryptUpdate(ctx, p_ui8Result, &len, p_pui8Data, p_ui32dataLength)) {
                EVP_CIPHER_CTX_free(ctx);
                return E_NOT_OK;
            }
            ciphertext_len = len;

            // Finalize the encryption. This handles PKCS#7 padding.
            // The padded bytes are written to p_ui8Result + ciphertext_len.
            if(1 != EVP_EncryptFinal_ex(ctx, p_ui8Result + len, &len)) {
                EVP_CIPHER_CTX_free(ctx);
                return E_NOT_OK;
            }
            ciphertext_len += len;

            // Clean up
            EVP_CIPHER_CTX_free(ctx);
            
            // Note: ciphertext_len is the actual number of bytes written to p_ui8Result.
            return E_OK;
        }

        virtual Security_ReturnType Decrypt( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength )
        {
            unsigned char key[32];
            unsigned char iv[16];
            std::fill(key, key + 32, 0xFF);
            std::fill(iv, iv + 16, 0x00);

            EVP_CIPHER_CTX *ctx;
            int len;
            int plaintext_len;

            // Create and initialize the context
            if(!(ctx = EVP_CIPHER_CTX_new())) return E_NOT_OK;

            // Initialize the decryption operation with AES-256-CBC
            if(1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) {
                EVP_CIPHER_CTX_free(ctx);
                return E_NOT_OK;
            }

            // Provide the message to be decrypted
            if(1 != EVP_DecryptUpdate(ctx, p_ui8Result, &len, p_pui8Data, p_ui32dataLength)) {
                EVP_CIPHER_CTX_free(ctx);
                return E_NOT_OK;
            }
            plaintext_len = len;

            // Finalize the decryption. 
            // This is where the PKCS#7 padding is checked and removed.
            if(1 != EVP_DecryptFinal_ex(ctx, p_ui8Result + len, &len)) {
                /* If this fails, it usually means the Key/IV are wrong 
                OR the data was corrupted (Padding Oracle).
                */
                EVP_CIPHER_CTX_free(ctx);
                return E_NOT_OK;
            }
            plaintext_len += len;

            // Clean up
            EVP_CIPHER_CTX_free(ctx);

            // Optional: Null-terminate if you know the result is a string
            // if (plaintext_len < p_ui32ResultLength) p_ui8Result[plaintext_len] = '\0';
            return E_OK;
        }

        virtual Security_ReturnType SignatureGenerate( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength )
        {
            //to do
            return E_OK;
        }

        virtual Security_ReturnType SignatureVerify( uint8_t* p_pui8Data, uint32_t p_ui32dataLength, uint8_t* p_ui8Result, uint32_t p_ui32ResultLength, uint8_t p_ui8ResultVerify )
        {
            //to do
            return E_OK;
        }
};