cmake_minimum_required(VERSION 3.20)
project(Lab5VariantComplexNumbers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_ASAN "Enable AddressSanitizer" ON)

if (ENABLE_ASAN AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(lab5Lib
    src/ComplexNumber.cpp
    src/ModulusIntervalCriterion.cpp
    src/Selection.cpp
    src/BinarySearchTree.cpp
)
target_include_directories(lab5Lib PUBLIC include)

add_executable(Lab5VariantComplexNumbers src/main.cpp)
target_link_libraries(Lab5VariantComplexNumbers PRIVATE lab5Lib)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab5_tests tests/test.cpp)
target_link_libraries(lab5_tests PRIVATE lab5Lib GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(lab5_tests)
