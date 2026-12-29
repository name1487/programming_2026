cmake_minimum_required(VERSION 3.10)
project(Lab6)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(main main.cpp)