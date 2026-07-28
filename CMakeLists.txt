cmake_minimum_required(VERSION 3.16)
project(ascii_adventure_game LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "This console game currently requires Windows (windows.h and conio.h).")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ascii_adventure_game src/main.cpp)

if(MSVC)
    target_compile_options(ascii_adventure_game PRIVATE /W3)
endif()
