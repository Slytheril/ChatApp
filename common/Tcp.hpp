#pragma once
#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "IConnection.hpp"
#include "INetwork.hpp"
#include "IThreadable.hpp"
#include "Guard.hpp"

#define SOCKET int
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1

#define PORT 8080
#define BUFFER_SIZE 1024

class TcpConnection: public IConnection
{
    public:
        TcpConnection(SOCKET p_oSocket): m_oSocket(p_oSocket), m_bIsAlive(true) {}
        virtual bool send_( uint8_t* p_aui8Data, uint32_t p_ui32DataLength )
        {
            send( m_oSocket, p_aui8Data, p_ui32DataLength, 0);
            return true;
        }

        virtual bool recv_( uint8_t* p_aui8Data, uint32_t* p_ui32DataLength )
        {
            if( m_bIsAlive )
            {
                char buffer[BUFFER_SIZE];
                int bytesReceived = recv(m_oSocket, buffer, BUFFER_SIZE - 1, 0);
                if (bytesReceived <= 0) {
                    std::cout << "[Server] Client disconnected." << std::endl;
                    m_bIsAlive = false;
                }
                else
                {
                    *p_ui32DataLength = bytesReceived;
                    std::copy( buffer, buffer + bytesReceived, p_aui8Data );
                    return true;
                }
            }
            return false;
        }

        virtual bool close_()
        {
            MutexGuard l_oMutexGuard;
            close( m_oSocket );
            m_bIsAlive = false;
            return true;
        }

        virtual bool isAlive()
        {
            return m_bIsAlive;
        }

    private:
        SOCKET m_oSocket;
        bool m_bIsAlive;
};

class TcpClient: public IClient
{
    public:
        virtual IConnection* connect_( std::string p_sName )
        {
            SOCKET l_oClientSocket = socket(AF_INET, SOCK_STREAM, 0);
            if (l_oClientSocket == INVALID_SOCKET) {
                std::cerr << "[Client] Socket creation failed!" << std::endl;
                return nullptr;
            }
            std::cout << "[Client] Socket created successfully." << std::endl;
            struct sockaddr_in serverAddr;
            memset(&serverAddr, 0, sizeof(serverAddr));
            serverAddr.sin_family = AF_INET;
            serverAddr.sin_port   = htons(PORT);

            // Convert IP address from string to binary form
            if (inet_pton(AF_INET, p_sName.c_str(), &serverAddr.sin_addr) <= 0) {
                std::cerr << "[Client] Invalid address!" << std::endl;
                close(l_oClientSocket);
                return nullptr;
            }

            if (connect(l_oClientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
                std::cerr << "[Client] Connection to server failed!" << std::endl;
                close(l_oClientSocket);
                return nullptr;
            }
            std::cout << "[Client] Connected to server at " << p_sName << ":" << PORT << std::endl;

            TcpConnection* l_oClientConnection = new TcpConnection( l_oClientSocket );
            return l_oClientConnection;
        }
};

class TcpServer: public IServer, public IThreadable
{
    public:
        virtual void open_( std::string p_sName )
        {
            m_oServerSocket = socket(AF_INET, SOCK_STREAM, 0);
            if (m_oServerSocket == INVALID_SOCKET)
            {
                std::cout << "[Server] Socket creation failed!" << std::endl;
            }
            else
            {
                std::cout << "[Server] Socket created successfully." << std::endl;
                int opt = 1;
                setsockopt(m_oServerSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
            }
            struct sockaddr_in serverAddr;
            memset(&serverAddr, 0, sizeof(serverAddr));
            serverAddr.sin_family      = AF_INET;         // IPv4
            serverAddr.sin_addr.s_addr = inet_addr(p_sName.c_str()); ;      // Accept connections on any interface
            serverAddr.sin_port        = htons(PORT);      // Convert port to network byte order

            if (bind(m_oServerSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
                std::cout << "[Server] Bind failed!" << std::endl;
                close( m_oServerSocket );
                return;
            }
            std::cout << "[Server] Bound to port " << PORT << "." << std::endl;
        }

        virtual void close_()
        {
            close(m_oServerSocket);
        }

        virtual void listen_()
        {
            if (listen(m_oServerSocket, SOMAXCONN) == SOCKET_ERROR) {
                std::cerr << "[Server] Listen failed!" << std::endl;
                close(m_oServerSocket);
                return;
            }
            std::cout << "[Server] Listening on port " << PORT << "..." << std::endl;

            startThread();
        }

        virtual void registerCallback( IServerCallback* p_oCallback )
        {
            MutexGuard l_oMutexGuard;
            if(p_oCallback)
                m_oCallBack = p_oCallback;
        }

        virtual void threadFunction()
        {
            while(1)
            {
                struct sockaddr_in clientAddr;
                int clientAddrLen = sizeof(clientAddr);

                SOCKET l_oClientSocket = accept(m_oServerSocket, (struct sockaddr*)&clientAddr, (socklen_t*)&clientAddrLen);
                if (l_oClientSocket == INVALID_SOCKET) {
                    std::cerr << "[Server] Accept failed!" << std::endl;
                    close(m_oServerSocket);
                    return;
                }

                char clientIP[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
                std::cout << "[Server] Client connected from " << clientIP  << ":" << ntohs(clientAddr.sin_port) << std::endl;
                if( m_oCallBack )
                {
                    TcpConnection *l_SocketClient = new TcpConnection( l_oClientSocket );
                    m_oCallBack->onClientConnected( l_SocketClient );
                }
            }
        }
    private:
        SOCKET m_oServerSocket;
        IServerCallback* m_oCallBack;
};