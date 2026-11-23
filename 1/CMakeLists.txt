cmake_minimum_required(VERSION 3.10)
project(OOPLabs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(OOPLabs
    source/main.cpp
    source/array_ops.cpp
    source/utils.cpp
)
