cmake_minimum_required(VERSION 3.10)
project(Lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Русские строки в исходниках должны компилироваться корректно (MSVC)
if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(main main.cpp functions.cpp)
target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})