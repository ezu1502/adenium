cmake_minimum_required(VERSION 3.20)

project(adenium
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(rosetools
    src/rosetools/rosetools.cpp
)
target_include_directories(rosetools
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_library(compiler]
    src/file.cpp
    src/lexer.cpp
)
target_include_directories(compiler
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)