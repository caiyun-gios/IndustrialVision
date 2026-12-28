
cmake_minimum_required(VERSION 3.16)

project(IndustrialVision
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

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