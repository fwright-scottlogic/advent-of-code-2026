# Advent of Code 2026

This is a monorepo for my solutions to Advent of Code 2026.
They will be written in C, aiming to be compilable on Windows + MSVC and Linux + GCC.
`CMake` is used for compilation.
Linux compilation is tested on WSL.

## Compilation
All commands below should be run within the sub-repositories.
Any `input` files from Advent of Code should be placed within the `bin/` directory of its relevant sub-repository.

### Windows
```
cmake . -B build
```
```
cmake --build ./build --config Release
```
`--config Release` is included to prevent the compiler flag `/RTC` being added, which happens automatically unless `Release` is specified.

### Linux 
```
cmake . -B build
```
```
cmake --build ./build
```

## Timing

Timing should be run like this (also within each sub-repository):
```
..\timecmd command
```

### Benchmarks
TBC
