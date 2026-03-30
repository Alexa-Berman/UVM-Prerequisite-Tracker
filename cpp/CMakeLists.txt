cmake_minimum_required(VERSION 4.0)
project(M1OP_aberman6)

set(CMAKE_CXX_STANDARD 17)

add_executable(M1OP_aberman6
        main.cpp
        Subject.cpp
        Subject.h
        Course.cpp
        Course.h
        CourseCatalog.cpp
        CourseCatalog.h
        User.cpp
        User.h
        insertionSort.h
)
