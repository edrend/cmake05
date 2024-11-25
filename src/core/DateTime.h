#pragma once
#include <chrono>
#include <iostream>
#include <iomanip>
#include <ctime>
#include <string>
#include <sstream>
#include <date/date.h>
#include <date/tz.h>
//#include <zoneinfo/zoneinfo.hpp>

class DateTime
{
  DateTime(unsigned long nanos);

    DateTime() ;

    DateTime(const std::chrono::system_clock::time_point& tp) : time_point_(tp) {}
    DateTime(std::chrono::nanoseconds ns) : time_point_(std::chrono::time_point_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now()) + ns) {}


    std::string to_string(const std::string& format = "%Y-%m-%d %H:%M:%S %z") const {
        std::time_t tt = std::chrono::system_clock::to_time_t(time_point_);
        std::tm* tm = std::localtime(&tt);

        std::stringstream ss;
        ss << std::put_time(tm, format.c_str());
        return ss.str();
    }

    void set_timezone(const std::string& timezone_name) {
        // Using zoneinfo library to handle timezones
 //       zoneinfo::set_timezone(timezone_name);
    }

private:
    std::chrono::system_clock::time_point time_point_;
};

