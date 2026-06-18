cmake_minimum_required(VERSION 4.1.2)
project(SemleksAI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SemleksAI
        main.cpp
        src/Tokenizer.cpp
        include/semleks/Tokenizer.h
        Merges/Merges.cpp
        Merges/Merges.h
)

target_include_directories(SemleksAI PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)