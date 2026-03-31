# Lab 1 Changes

This repository keeps my completed `lab1` work and summarizes the main changes made on top of the original course repository.

## `bugs`

- Fixed the factorial base-case comparison bug (`==` instead of `=`).
- Reworked the Fibonacci implementation to avoid invalid recursion and uninitialized state.
- Removed the invalid `factorial(-1)` call and replaced it with an explicit message.
- Fixed the Fibonacci launcher to use a valid stack-allocated `Fibo` object.
- Removed the incorrect `memset` on the `nb` parameter in `floor_mean`.

## `saxpy`

- Fixed the dynamic allocation bug by allocating `x` once before initialization.
- Added allocation failure handling.
- Released allocated memory before exit.
- Returned `0` on success instead of `1`.

## `stream`

- Switched `fmt` integration to `find_package(fmt REQUIRED)`.
- Implemented timing with `std::chrono`.
- Reported average execution time and derived bandwidth in GB/s.
- Benchmarked `stream::mul` and `stream::triad`.
- Added result files for strong-scaling and weak-scaling runs.

## `vector`

- Added missing CMake files for building the exercise.
- Fixed the size assertion in `Vector::add`.
- Added a checksum in the benchmark loop to prevent the computation from being optimized away.
- Recorded benchmark outputs for GCC and Clang optimization levels.

## `mol-dyn`

- Enabled OpenMP in CMake.
- Linked the molecular dynamics target against `OpenMP::OpenMP_CXX`.
- Parallelized force computation with thread-local force buffers and OpenMP reductions.

## Repository notes

- Build directories, profiling artifacts, generated binaries, and compiler dump files are ignored through the repository `.gitignore`.
- `lab2` is intentionally kept at the original repository state in this version.
