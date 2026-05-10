cmake_minimum_required(VERSION 3.16)

project(DataPath LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable( datapath
    src/main.cpp
    src/FileTape.cpp
    src/TapeSorter.cpp
)

add_executable( create_input_tape
    src/CreateInputTape.cpp
)

target_include_directories(datapath PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(datapath PRIVATE /W4 /permissive-)
else()
    target_compile_options(datapath PRIVATE -Wall -Wextra -Wpedantic)
endif()