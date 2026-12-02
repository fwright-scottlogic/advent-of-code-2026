#[[
    If compiling with MSVC on Windows, use this command:    

    cmake --build ./build --config Release

    This ensures that RTC is not used, which conflicts with the optimization flag /O2.
]]

cmake_minimum_required(VERSION 3.10)
project(FULMINATING_FARMLAND C)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${PROJECT_SOURCE_DIR}/bin>)

if (MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O3 -Wall -Wextra -pedantic)
endif()

add_executable(first src/first.c src/shared.c)
target_include_directories(first PRIVATE include)
add_executable(second src/second.c src/shared.c)
target_include_directories(second PRIVATE include)
