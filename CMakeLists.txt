cmake_minimum_required(VERSION 3.16)
project(word-stats LANGUAGES CXX)

add_executable(wordstats
    src/main.cpp
    src/str_utils.cpp
    src/analyzer.cpp
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

target_include_directories(wordstats PRIVATE include)