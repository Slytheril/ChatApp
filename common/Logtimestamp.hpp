#pragma once
#include "ITimeStamp.hpp"
#include <iomanip>
#include <ctime>

class Logtime: public ITimeStamp
{
    public:
        virtual std::string get_cur_time()
        {
            std::time_t now = std::time(nullptr);
            std::tm* localTime = std::localtime(&now);

            char buffer[80];
            // Format: 6:57PM 4/2/2026
            // Note: %e provides day of month without leading zero (platform dependent)
            // %l (lowercase L) provides hour without leading zero on some systems
            std::strftime(buffer, sizeof(buffer), "%I:%M%p %m/%d/%Y", localTime);

            return std::string(buffer);
        }
};