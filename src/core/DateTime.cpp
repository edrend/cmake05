#include <date/date.h>
#include <date/tz.h>
#include <sstream>

#include "DateTime.h"

DateTime::DateTime() : time_point_(std::chrono::system_clock::now()) {
  double seconds = 1;
  // std::chrono::system_clock::duration d =
  // duration_cast<std::chrono::system_clock::duration>(std::chrono::duration<double>(seconds));
}

DateTime::DateTime(const std::chrono::system_clock::time_point &tp)
    : time_point_(tp) {}

DateTime::DateTime(std::chrono::milliseconds ns)
    : time_point_(std::chrono::time_point_cast<std::chrono::nanoseconds>(
                      std::chrono::system_clock::now()) +
                  ns) {}

DateTime::DateTime(const uint32_t years, const uint32_t months,
                   const uint32_t days, const uint32_t hours,
                   const uint32_t minutes, const uint32_t secodnds) {
  date::year_month_day ymd{date::year(years), date::month(months),
                           date::day(days)};
  date::local_days ld{ymd};
  _zoned_time = date::make_zoned("UTC", ld);
}

std::string DateTime::to_string(const std::string &format) const {
  std::time_t tt = std::chrono::system_clock::to_time_t(time_point_);
  std::tm *tm = std::localtime(&tt);

  std::stringstream ss;
  ss << std::put_time(tm, format.c_str());
  return ss.str();
}
