cmake_minimum_required(VERSION 3.10)

project(RotatingSquare C)

set(CMAKE_C_STANDARD 99)

add_executable(pong main.c)

find_package(raylib REQUIRED)

target_link_libraries(pong raylib)
