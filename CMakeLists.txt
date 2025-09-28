cmake_minimum_required(VERSION 3.10)
project(c-todo VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(include)
add_subdirectory(src)