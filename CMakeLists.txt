cmake_minimum_required(VERSION 3.29)
project(qvmlbr)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(qvmlbr
        graph.cpp
        graph.h
        FastList.cpp
        FastList.h
        main.cpp
        Matrix.cpp
        Matrix.h
        tests.cpp
        tests.h
        FastList_tests.cpp
)
