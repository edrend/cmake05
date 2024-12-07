#pragma once
#include <chrono>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <ctime>
#include <string>
#include <date/date.h>
#include <date/tz.h>

using datetime = date::zoned_time<std::chrono::milliseconds>;

class DateTime
{
public:
  DateTime(unsigned long milliseconds);

    DateTime();

    DateTime(const std::chrono::system_clock::time_point& tp);
    
    DateTime(std::chrono::milliseconds ns);
  
    DateTime(const uint32_t years, const uint32_t months, const uint32_t days, const uint32_t hours, const uint32_t minutes, const uint32_t secodnds);

    std::string to_string(const std::string& format = "%Y-%m-%d %H:%M:%S %z") const;
    void set_timezone(const std::string& timezone_name) {
        // Using zoneinfo library to handle timezones
 //       zoneinfo::set_timezone(timezone_name);
    }

private:
    std::chrono::system_clock::time_point time_point_;
    datetime _zoned_time;
};

