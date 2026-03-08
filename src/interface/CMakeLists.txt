#pybind11_add_module(binding pybind.cpp)
add_library(binding MODULE  
    pybind.cpp)
nanobind_add_module(nbind nbind.cpp)
target_link_libraries(nbind 
        PRIVATE
        core 
        )
target_link_libraries(binding
        PRIVATE
        core
        pybind11::pybind11
        date::date
      )
#        pybind11::lto
#        pybind11::embed
#        pybind11::module)
pybind11_extension(binding)
