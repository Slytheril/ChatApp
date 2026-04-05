#pragma once

#include "Guard.hpp"

template<class T>
class ISingleton
{
    public:
        static T& getInstance()
        {
            MutexGuard l_oMutexGuard;
            static T instance;
            static bool Initialized = false;
            if( Initialized == false )
            {
                Initialized = true;
                instance.Init();
            }
            return instance;
        }
        virtual void Init() = 0;
};

#define INHERIT(x)  public ISingleton<x>
#define IMPLEMENT(x)    friend class ISingleton<x>; public: virtual void Init();