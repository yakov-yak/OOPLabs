cmake_minimum_required(VERSION 3.20)

project(Lab4CelestialBodies LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)

add_library(Lab4Lib
    src/celestial_body.cpp
    src/star.cpp
    src/planet.cpp
    src/moon.cpp
    src/body_collection.cpp
)

target_include_directories(Lab4Lib PUBLIC include)

add_executable(Lab4CelestialBodies
    src/main.cpp
)

target_link_libraries(Lab4CelestialBodies PRIVATE Lab4Lib)

include(CTest)

if(BUILD_TESTING)

    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(Lab4CelestialBodiesTests
        tests/celestial_tests.cpp
    )

    target_link_libraries(Lab4CelestialBodiesTests
        PRIVATE
        Lab4Lib
        GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(Lab4CelestialBodiesTests)

endif()

foreach(target Lab4Lib Lab4CelestialBodies)
    target_compile_options(${target} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endforeach()

if(BUILD_TESTING)
    target_compile_options(Lab4CelestialBodiesTests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

if(ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    foreach(target Lab4Lib Lab4CelestialBodies Lab4CelestialBodiesTests)
        target_compile_options(${target} PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )

        target_link_options(${target} PRIVATE
            -fsanitize=address,undefined
        )
    endforeach()
endif()