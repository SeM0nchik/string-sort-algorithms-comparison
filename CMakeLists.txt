cmake_minimum_required(VERSION 3.20)
project(StringSortAlgorithmsComparison)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(benchmark src/main.cpp)
target_compile_options(benchmark PRIVATE -O2)
