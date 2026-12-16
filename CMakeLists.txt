cmake_minimum_required(VERSION 3.10)
project(lab6_majority CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(majority_core
    src/naive_majority.cpp
    src/boyer_moore_majority.cpp
    src/io.cpp
    src/benchmark.cpp
    src/tests.cpp
)
target_include_directories(majority_core PUBLIC include)

add_executable(lab6_majority src/main.cpp)
target_link_libraries(lab6_majority PRIVATE majority_core)

