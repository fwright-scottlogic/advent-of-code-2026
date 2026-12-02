cmake_minimum_required(VERSION 3.10)
project(FULMINATING_FARMLAND C)
find_package(OpenMP REQUIRED)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${PROJECT_SOURCE_DIR}/bin>)

if (MSVC)
    add_compile_options(/O2 /W4)
    #[[Running `cmake --build ./build --config Release` stops RTC from being used, allowing this flag combination.]]
else()
    add_compile_options(-O3 -Wall -Wextra -pedantic)
endif()

add_executable(first src/first.c src/shared.c)
target_include_directories(first PRIVATE include)
add_executable(second src/second.c src/shared.c)
target_include_directories(second PRIVATE include)

target_link_libraries(second
    PRIVATE
        OpenMP::OpenMP_C
)
