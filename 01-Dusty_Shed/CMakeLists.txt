cmake_minimum_required(VERSION 3.10)
project(DUSTY_SHED C)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)

if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

add_executable(main src/main.c src/leaderboard.c)
target_include_directories(main PRIVATE include)
