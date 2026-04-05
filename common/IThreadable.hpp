#pragma once
#include <thread>
#include "Guard.hpp"

class IThreadable
{
    public:
        static void* threadFunc_(void* arg)
        {
            ((IThreadable*)arg)->threadFunction();
            return 0;
        };
        virtual void threadFunction() = 0;
        void startThread()
        {
            pthread_create(&m_tID, NULL, threadFunc_, this);
        }
        void stopThread()
        {
            {
                MutexGuard l_oMutexGuard;
                pthread_cancel( m_tID );
            }
            pthread_join( m_tID, NULL );
        }
    private:
        pthread_t m_tID;
};