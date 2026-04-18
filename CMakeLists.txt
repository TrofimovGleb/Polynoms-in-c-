cmake_minimum_required(VERSION 3.28)
project(NP)

set(CMAKE_CXX_STANDARD 26)

add_executable(NP main.cpp
        Monom.h
        Polynom.h)
