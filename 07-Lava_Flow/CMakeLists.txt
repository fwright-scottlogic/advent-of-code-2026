#[[
    If compiling with MSVC on Windows, use this command:    

    cmake --build ./build --config Release

    This ensures that RTC is not used, which conflicts with the optimization flag /O2.
]]

cmake_minimum_required(VERSION 3.10)
project(RHYTHMIC_FACTORY C)
find_package(OpenMP REQUIRED)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${PROJECT_SOURCE_DIR}/bin>)

if (MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O3 -Wall -Wextra -pedantic -Werror -Wno-implicit-fallthrough)
endif()

add_executable(first07 src/first.c src/dependencies.c src/positions.c)
target_include_directories(first07 PRIVATE include)
target_link_libraries(first07 PRIVATE OpenMP::OpenMP_C)
add_executable(second07 src/second.c src/dependencies.c src/positions.c)
target_include_directories(second07 PRIVATE include)
target_link_libraries(second07 PRIVATE OpenMP::OpenMP_C)
