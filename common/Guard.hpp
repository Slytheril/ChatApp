#pragma once
#include <mutex>

class MutexGuard
{
    public:
    MutexGuard()
    {
        mtx.lock();
    }
    ~MutexGuard()
    {
        mtx.unlock();
    }
    private:
        std::mutex mtx;
};