cmake_minimum_required(VERSION 3.16)

project(infotecs_logger LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

find_package(Threads REQUIRED)

option(BUILD_TESTING "Build unit tests" ON)

add_subdirectory(logger)
add_subdirectory(app)
add_subdirectory(stats)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
