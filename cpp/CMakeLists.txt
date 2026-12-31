
cmake_minimum_required(VERSION 3.16)

project(IndustrialVision
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

enable_testing()

find_package(GTest REQUIRED)
find_package(OpenCV 4 REQUIRED COMPONENTS core)
find_package(Threads REQUIRED)

# Core static library
add_library(vision_core STATIC
    src/Frame.cpp
    src/Timer.cpp
)

target_include_directories(vision_core
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(vision_core
    PUBLIC
    ${OpenCV_LIBS}
)

target_compile_options(vision_core
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Main application
add_executable(vision_app
    apps/main.cpp
)

target_link_libraries(vision_app
    PRIVATE
    vision_core
    Threads::Threads
)

target_compile_options(vision_app
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_executable(timer_demo
    apps/timer_demo.cpp
)

target_link_libraries(timer_demo
    PRIVATE
    vision_core
    Threads::Threads    
)

add_executable(debug_demo
    apps/debug_demo.cpp
)

add_executable(vision_tests
    tests/test_frame.cpp
    tests/test_timer.cpp
)

target_link_libraries(vision_tests
    PRIVATE
    vision_core
    GTest::gtest_main
    Threads::Threads
)
include(GoogleTest)
gtest_discover_tests(vision_tests PROPERTIES DISCOVERY_TIMEOUT 60)

add_executable(linux_io_demo
    apps/linux_io_demo.cpp
)

add_executable(process_demo
    apps/process_demo.cpp
)

add_executable(signal_demo
    apps/signal_demo.cpp
)

add_executable(thread_demo
    apps/thread_demo.cpp
)

target_link_libraries(thread_demo
    PRIVATE
    Threads::Threads
)

add_executable(multi_thread_demo
    apps/multi_thread_demo.cpp
)

target_link_libraries(multi_thread_demo
    PRIVATE
    Threads::Threads
)

add_executable(thread_timing_demo
    apps/thread_timing_demo.cpp
)

target_link_libraries(thread_timing_demo
    PRIVATE
    vision_core
    Threads::Threads
)

add_executable(race_condition_demo
    apps/race_condition_demo.cpp
)

target_link_libraries(race_condition_demo
    PRIVATE
    Threads::Threads
)

add_executable(mutex_demo
    apps/mutex_demo.cpp
)

target_link_libraries(mutex_demo
    PRIVATE
    Threads::Threads
)

add_executable(unique_lock_demo
    apps/unique_lock_demo.cpp
)

target_link_libraries(unique_lock_demo
    PRIVATE
    Threads::Threads
)

add_executable(thread_safe_output
    apps/thread_safe_output.cpp
)

target_link_libraries(thread_safe_output
    PRIVATE
    Threads::Threads
)

add_executable(condition_variable_demo
    apps/condition_variable_demo.cpp
)

target_link_libraries(condition_variable_demo
    PRIVATE
    Threads::Threads
)

add_executable(producer_consumer_demo
    apps/producer_consumer_demo.cpp
)

target_link_libraries(producer_consumer_demo
    PRIVATE
    Threads::Threads
)

add_executable(multi_consumer_demo
    apps/multi_consumer_demo.cpp
)

target_link_libraries(multi_consumer_demo
    PRIVATE
    Threads::Threads
)

add_executable(atomic_demo
    apps/atomic_demo.cpp
)

target_link_libraries(atomic_demo
    PRIVATE
    Threads::Threads
)

add_executable(atomic_stop_demo
    apps/atomic_stop_demo.cpp
)

target_link_libraries(atomic_stop_demo
    PRIVATE
    Threads::Threads
)

add_executable(bounded_queue_demo
    apps/bounded_queue_demo.cpp
)

target_link_libraries(bounded_queue_demo
    PRIVATE
    vision_core
    Threads::Threads
)

add_executable(queue_shutdown_demo
    apps/queue_shutdown_demo.cpp
)

target_link_libraries(queue_shutdown_demo
    PRIVATE
    vision_core
    Threads::Threads
)

add_executable(deadlock_demo
    apps/deadlock_demo.cpp
)

target_link_libraries(deadlock_demo
    PRIVATE
    Threads::Threads
)

add_executable(tsan_race_demo
    apps/tsan_race_demo.cpp
)

target_link_libraries(tsan_race_demo
    PRIVATE
    Threads::Threads
)

add_executable(asan_demo
    apps/asan_demo.cpp
)

target_link_libraries(asan_demo
    PRIVATE
    Threads::Threads
)

add_executable(queue_stress_demo
    apps/queue_stress_demo.cpp
)

target_include_directories(queue_stress_demo
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(queue_stress_demo
    PRIVATE
    Threads::Threads
)