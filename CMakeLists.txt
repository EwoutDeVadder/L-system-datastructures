cmake_minimum_required(VERSION 3.28)
project(L_systems)

set(CMAKE_CXX_STANDARD 17)

add_library(L_systems INTERFACE)
target_include_directories(L_systems INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(test_main main.cpp)
target_link_libraries(test_main PRIVATE L_systems)