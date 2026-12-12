cmake_minimum_required(VERSION 4.0)
project(HW5)

set(CMAKE_CXX_STANDARD 20)

add_executable(HW5 main.cpp
        baseballElimination/baseballElimination.h
        baseballElimination/baseballElimination.cpp)
