cmake_minimum_required(VERSION 3.28)
project(L_systems)

set(CMAKE_CXX_STANDARD 17)

add_library(L_systems STATIC library.cpp
        main.cpp)
