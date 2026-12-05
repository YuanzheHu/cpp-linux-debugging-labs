cmake_minimum_required(VERSION 3.16)
project(use-after-free-asan C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic -fsanitize=address -fno-omit-frame-pointer)
add_link_options(-fsanitize=address)

add_executable(buggy buggy.c)
add_executable(fixed fixed.c)
