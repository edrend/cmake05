#pybind11_add_module(binding pybind.cpp)
add_library(binding MODULE  
    pybind.cpp)
  #add_library(nbind MODULE  
# nbind.cpp)
#target_link_libraries(binding PRIVATE pybind11::embed)
nanobind_add_module(nbind nbind.cpp)
target_link_libraries(nbind 
        PRIVATE
        core 
        )
#target_link_libraries(binding
#        PRIVATE
#        core
#        fmt::fmt
#        pybind11::lto
#        pybind11::embed
#        pybind11::module)
target_link_libraries(binding
        PRIVATE
        core
        pybind11::pybind11)
pybind11_extension(binding)
