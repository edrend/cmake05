add_library(core SHARED
        Curve.cpp
        Point.cpp
)
set_target_properties(core PROPERTIES POSITION_INDEPENDENT_CODE ON)
