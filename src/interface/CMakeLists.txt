pybind11_add_module(binding pybind.cpp)
#install(TARGETS example DESTINATION .)

target_link_libraries(binding
        PRIVATE
        core
        fmt::fmt
        pybind11::lto
        pybind11::embed
        pybind11::module)