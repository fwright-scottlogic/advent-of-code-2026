#[[
    If compiling with MSVC on Windows, use this command:    

    cmake --build ./build --config Release

    This ensures that RTC is not used, which conflicts with the optimization flag /O2.
]]

cmake_minimum_required(VERSION 3.10)
project(RHYTHMIC_FACTORY C)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${PROJECT_SOURCE_DIR}/bin>)

if (MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O3 -Wall -Wextra -pedantic -Wno-implicit-fallthrough)
endif()

add_executable(first06 src/first.c src/shared.c)
target_include_directories(first06 PRIVATE include)
add_executable(second06 src/second.c src/shared.c)
target_include_directories(second06 PRIVATE include)
find_library(MATH_LIBRARY m)
if(MATH_LIBRARY)
    target_link_libraries(first06
        PRIVATE
            m #[[ math.h ]])
    target_link_libraries(second06
        PRIVATE
            m #[[ math.h ]])
endif()
