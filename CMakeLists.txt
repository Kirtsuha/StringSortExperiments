cmake_minimum_required(VERSION 3.29)
project(SET_9)

set(CMAKE_CXX_STANDARD 20)

add_executable(merge_sort merge_sort.cpp)
add_executable(quick_sort quick_sort.cpp)
add_executable(radix_sort radix_sort.cpp)
add_executable(radix_quick_sort radix_quick_sort.cpp)
add_executable(main main.cpp
        CompareCounter.h
        SorterAdapter.h)