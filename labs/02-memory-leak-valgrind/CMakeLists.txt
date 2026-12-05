cmake_minimum_required(VERSION 3.16)
project(memory-leak-valgrind C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(buggy buggy.c)
add_executable(fixed fixed.c)

# Register both binaries as CTest tests so `ctest -T memcheck` can run them under Valgrind.
include(CTest)
add_test(NAME buggy_run COMMAND buggy)
add_test(NAME fixed_run COMMAND fixed)
