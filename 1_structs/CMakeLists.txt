cmake_minimum_required(VERSION 3.16)

project(Lab1Struct LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Lab1StructLib
    src/array_ops.cpp
    src/utils.cpp
) 

# папка include
target_include_directories(Lab1StructLib PUBLIC ./include)

add_executable(Lab1Struct
    src/main.cpp
)

target_link_libraries(Lab1Struct PRIVATE Lab1StructLib)

# модуль CMAKE для использования внешних зависимостей
include(FetchContent)

# объявляет переменную зависимости
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
# даёт проекту доступ к зависимости
FetchContent_MakeAvailable(googletest)

# подключает встроенную систему тестирования CMAKE
include(CTest)

# чтобы можно было забилдить без тестов
if(BUILD_TESTING)
    # отдельный исполняемый файл для тестов
    add_executable(Lab1StructTests
        tests/test_variant.cpp
    )
    # подключаем наши и гугловские библиотеки
    target_link_libraries(Lab1StructTests
        PRIVATE
        Lab1StructLib
        GTest::gtest_main
    )
    include(GoogleTest)
    gtest_discover_tests(Lab1StructTests)
endif()