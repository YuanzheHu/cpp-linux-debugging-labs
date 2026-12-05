cmake_minimum_required(VERSION 3.16)
project(deadlock-gdb CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

find_package(Threads REQUIRED)

add_executable(buggy buggy.cpp)
add_executable(fixed fixed.cpp)

target_link_libraries(buggy PRIVATE Threads::Threads)
target_link_libraries(fixed PRIVATE Threads::Threads)
