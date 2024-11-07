#pybind11_add_module(binding pybind.cpp)
add_library(binding MODULE  
    pybind.cpp)
#install(TARGETS example DESTINATION .)
#target_link_libraries(binding PRIVATE pybind11::embed)

target_link_libraries(binding
        PRIVATE
        core
        fmt::fmt
        pybind11::lto
        pybind11::embed
        pybind11::module)
pybind11_extension(binding)
