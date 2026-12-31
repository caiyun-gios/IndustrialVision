# Industrial Vision Edge System

## Project Overview

An industrial anomaly detection system based on
Jetson Orin Nano Super and C++17.

## Development Environment

- Ubuntu 22.04.5 LTS
- Jetson Linux R36.4.7
- GCC/G++ 11.4.0
- CMake 3.22.1
- OpenCV 4.10.0
- CUDA 12.6
- TensorRT 10.7
- Python 3.10.12

## Development Progress

- Day 1: Environment verification and project initialization.

- Day 2: Implemented Frame module and core static library.

- Day 3: Implemented RAII, smart pointer ownership,
  Frame copy/move semantics and exception handling.

- Day 5: Integrated GDB debugging and GoogleTest.
- Added Frame and Timer unit tests.
- Verified Debug and Release builds.

- Day 6: Learned Linux process and file descriptor management.
- Implemented POSIX file I/O and fork/waitpid experiments.

- Day 7: Implemented Linux SIGINT and SIGTERM handling.
- Added graceful application shutdown.

- Day 8: Implemented C++ multithreading with std::thread.
- Added thread creation, joining, lambda and timing experiments.

- Day 9: Implemented mutex-based thread synchronization.
- Added lock_guard and unique_lock experiments.
- Verified shared counter correctness.
- Implemented thread-safe console output.

- Day 10: Implemented condition variable synchronization.
- Added producer-consumer experiments.
- Implemented multiple consumer threads.
- Verified queue draining and graceful thread shutdown.

- Day 11: Implemented atomic operations and thread stop control.
- Added thread-safe BoundedQueue template.
- Implemented blocking push and pop operations.
- Added queue capacity control and graceful shutdown.
- Verified empty and full queue shutdown behavior.

- Day 11: Implemented atomic operations and thread stop control.
- Added thread-safe BoundedQueue template.
- Implemented blocking push and pop operations.
- Added queue capacity control and graceful shutdown.
- Verified empty and full queue shutdown behavior.

- Day 12: Implemented deadlock prevention using scoped_lock.
- Added ThreadSanitizer data race detection experiment.
- Added AddressSanitizer memory error detection.
- Implemented multi-producer multi-consumer stress testing.
- Verified BoundedQueue with 100000 tasks.