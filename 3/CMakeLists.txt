cmake_minimum_required(VERSION 3.20)

project(Lab3IPaddress LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Lab3Lib
    src/ip_address_set.cpp
    src/ip_address.cpp
)

# папка include
target_include_directories(Lab3Lib PUBLIC ./include)

add_executable(Lab3IPaddresSet
    src/main.cpp
)

target_link_libraries(Lab3IPaddresSet PRIVATE Lab3Lib)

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
    add_executable(Lab3Tests
        tests/ip_address_set_test.cpp
    )
    # подключаем наши и гугловские библиотеки
    target_link_libraries(Lab3Tests
        PRIVATE
        Lab3Lib
        GTest::gtest_main
    )
    include(GoogleTest)
    gtest_discover_tests(Lab3Tests)
endif()