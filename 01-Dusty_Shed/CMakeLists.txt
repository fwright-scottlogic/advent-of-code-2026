cmake_minimum_required(VERSION 3.10)
project(DUSTY_SHED C)
find_package(OpenMP REQUIRED)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/lib)

add_executable(main src/main.c)
target_compile_options(main PRIVATE "-O3" "-Wall" "-Werror" "-pedantic")
target_link_libraries(main
    PRIVATE
        OpenMP::OpenMP_C
)
