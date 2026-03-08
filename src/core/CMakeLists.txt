add_library(core SHARED
        Curve.cpp
        Point.cpp
        DateTime.cpp
        Calculator.cpp
        Specification.cpp
)
set_target_properties(core PROPERTIES POSITION_INDEPENDENT_CODE ON)

target_link_libraries(core 
  PRIVATE
    date::date
    date::date-tz)
