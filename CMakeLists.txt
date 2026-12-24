cmake_minimum_required(VERSION 3.20)
project(SemleksAI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SemleksAI
        main.cpp
        src/Tokenizer.cpp
        include/semleks/Tokenizer.h
        Merges/Merges.cpp
        Merges/Merges.h
        src/Matrix/Matrix.cpp
        include/semleks/Matrix/Matrix.h
        src/Embedding/Embedding.cpp
        include/semleks/Embedding/Embedding.h
        src/Math.cpp
        include/semleks/Math.h
        include/semleks/Common.h
        src/Trainer/Trainer.cpp
        include/semleks/Trainer/Trainer.h
        src/Trainer/OutputLayer.cpp
        include/semleks/Trainer/OutputLayer.h
)

target_include_directories(SemleksAI PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_definitions(SemleksAI PRIVATE
        SEMLEKSAI_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
