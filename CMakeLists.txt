cmake_minimum_required(VERSION 3.10)
project(DynamicArray_Task2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(demo
    main.cpp
    dynamic_array.cpp
    dynamic_array.h
)

if(MSVC)
    target_compile_options(demo PRIVATE /W4 /utf-8)
else()
    target_compile_options(demo PRIVATE -Wall -Wextra -pedantic)
endif()
