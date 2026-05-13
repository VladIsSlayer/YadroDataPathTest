cmake_minimum_required(VERSION 3.16)

project(DataPath LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(datapath
    src/main.cpp
    src/FileTape.cpp
    src/TapeTiming.cpp
    src/TapeSorter.cpp
)

add_executable(create_input_tape
    src/CreateInputTape.cpp
)

add_executable(verify_sort
    src/VerifySort.cpp
)

add_executable(unit_tests
    tests/test_file.cpp
    src/FileTape.cpp
    src/TapeTiming.cpp
    src/TapeSorter.cpp
)

target_include_directories(datapath PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(unit_tests PRIVATE GTest::gtest_main)

if(MSVC)
    target_compile_options(datapath PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(verify_sort PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(unit_tests PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(create_input_tape PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(datapath PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(verify_sort PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(unit_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME verify_sort_default COMMAND verify_sort WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME unit_tests COMMAND unit_tests WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
