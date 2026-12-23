cmake_minimum_required(VERSION 3.20)
project(university_stl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(university_core src/domain.cpp src/university.cpp)
target_include_directories(university_core PUBLIC include)

add_executable(university src/main.cpp src/menu.cpp)
target_link_libraries(university PRIVATE university_core)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(university_tests tests/university_test.cpp src/menu.cpp)
    target_link_libraries(university_tests PRIVATE university_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(university_tests)
endif()
