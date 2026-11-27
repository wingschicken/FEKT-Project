
cmake_minimum_required(VERSION 3.8)

project(CMakeProject1 C)

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(CMakeProject1 "Restaurace.c" "Restaurace.h" "RestauraceDB.c")
