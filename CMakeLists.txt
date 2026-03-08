cmake_minimum_required(VERSION 3.28)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
project(bench LANGUAGES CXX)

# Setup vcpkg script with CMake (note: should be placed before project() call)
set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/../vcpkg/scripts/buildsystems/vcpkg.cmake CACHE STRING "Vcpkg toolchain file")

#set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_LIST_DIR}/src/CMake/")

message("Make file ${CMAKE_TOOLCHAIN_FILE}")
set(CMAKE_CXX_STANDARD 23 CACHE STRING "C++ version selection")  # or 11, 14, 17, 20
set(CMAKE_CXX_STANDARD_REQUIRED ON)  # optional, ensure standard is supported
set(CMAKE_CXX_EXTENSIONS OFF)  # optional, keep compiler extensions off
set(_BSD_SOURCE ON)


set(Python_ROOT_DIR $ENV{CONDA_PREFIX})
find_package(Python COMPONENTS Interpreter Development REQUIRED)
find_package(pybind11 CONFIG REQUIRED)
find_package(nanobind CONFIG REQUIRED)
find_package(EnTT CONFIG REQUIRED)
find_package(date CONFIG REQUIRED)
find_package(fmt REQUIRED)

message("Found Python ${PYTHON_EXECUTABLE} version: ${Python_VERSION}")
message("Found pybind ${pybind11_VERSION}")
message("Found fmd ${fmt_VERSION}")
message("Found date ${date_VERSION}")
#find_package(range-v3 REQUIRED)
#find_package(cxxopts REQUIRED)


# https://github.com/smfrpc/smf/blob/master/cmake/smfc_generator.cmake#L58-L69
#include_directories(${CMAKE_CURRENT_BINARY_DIR}/src)
add_subdirectory(src/core)
add_subdirectory(src/interface)

#pybind11_add_module(binding src/interface/pybind.cpp)
#target_link_libraries(binding PRIVATE pybind11::pybind11)
#        range-v3::range-v3
#        cxxopts::cxxopts)
# set the CXX flag to turn off compile optimization
#set(CMAKE_CXX_FLAGS "-g -O0")
# -fsanitize=address -fno-omit-frame-pointer
#add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
#add_link_options(-fsanitize=address -fno-omit-frame-pointer)
#PRIVATE 
