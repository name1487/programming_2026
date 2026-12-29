cmake_minimum_required(VERSION 3.10)
project(Lab8)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Lab8 Main.cpp)

if(MSVC)
    target_compile_options(Lab8 PRIVATE /utf-8)
endif()
