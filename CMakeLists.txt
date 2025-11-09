cmake_minimum_required(VERSION 3.30)
project(qvmlbr)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Library (shared source between main app and tests)
add_library(qvmlbr_lib STATIC
        Algorithms.h
        Concepts.h
        ExampleMatrices.cpp
        ExampleMatrices.h
        Exceptions.cpp
        Exceptions.h
        Fraction.h
        Graph.h
        Import.h
        Matrix.h
        Pair.h
        Queue.h
        Simplex.h
        Stackvector.h
        Vector.h
)

# Define the public header file set for the library
target_sources(qvmlbr_lib PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/Algorithms.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Concepts.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Exceptions.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Fraction.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Graph.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Import.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Matrix.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Pair.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Queue.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Simplex.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Stackvector.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Vector.h
)

# Main executable
add_executable(qvmlbr main.cpp)
target_link_libraries(qvmlbr PRIVATE qvmlbr_lib)

# Include tests directory
add_subdirectory(tests)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-terminate")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-unused-result")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-sign-compare")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")