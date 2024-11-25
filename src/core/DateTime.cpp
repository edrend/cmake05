#include "DateTime.h"

DateTime::DateTime() : time_point_(std::chrono::system_clock::now())
{

}
