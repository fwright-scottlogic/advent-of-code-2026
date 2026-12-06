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
cmake . -B build --preset msvc
```
```
cmake --build ./build --config Release
```
`--preset msvc` is added to make overriding its defaults easier, and `--config Release` is included to prevent the compiler flag `/RTC` being added, which happens automatically unless `Release` is specified.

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
Runs were timed using the above command. An average was taken over 100 runs.

| Day | Part 1&mdash;Windows + MSVC | Part 2&mdash;Windows + MSVC | Part 1&mdash;WSL + GCC | Part 2&mdash;WSL + GCC |
|:---:|:---------------------------:|:---------------------------:|:----------------------:|:----------------------:|
| 1*  | 759ms                       | 759ms                       | 8ms                    | 8ms                    |
| 2   | 867ms                       | 850ms                       | 8ms                    | 7ms                    |
| 3   | 616ms                       | N/A                         | N/A                    | N/A                    |
| 4   | 614ms                       | 635ms                       | 9ms                    | 10ms                   |
| 5   | N/A                         | N/A                         | 8ms                    | 186ms                  |
| 6   | 550ms                       | 537ms                       | N/A                    | N/A                    |

*Both parts for day 1 were packaged into the same executable. I might amend this at some point.


## Known Issues
* Both parts for day 1 were packaged into the same executable
* Day 3 part 2 returns the wrong answer (0)
* Day 3 has a parse error on WSL
* Day 5 just doesn't run on Windows
* Day 6 on WSL has a segfault whilst parsing `input`