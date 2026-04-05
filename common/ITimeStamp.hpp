#pragma once
#include <iostream>

class ITimeStamp
{
    public:
        virtual std::string get_cur_time() = 0;
};