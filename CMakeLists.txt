cmake_minimum_required(VERSION 3.28)
project(L_systems)

set(CMAKE_CXX_STANDARD 17)

# CPP library

add_library(L_systems INTERFACE)
target_include_directories(L_systems INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(test_main main.cpp)
target_link_libraries(test_main PRIVATE L_systems)

# Python

find_package(Python COMPONENTS Interpreter Development REQUIRED)
execute_process(COMMAND ${Python_EXECUTABLE} -m pybind11 --cmakedir
        OUTPUT_VARIABLE pybind11_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(lsystem_cpp python_wrapper.cpp)
target_link_libraries(lsystem_cpp PRIVATE L_systems)

set_target_properties(lsystem_cpp PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(lsystem_cpp PRIVATE -static-libgcc -static-libstdc++ -static)
endif()