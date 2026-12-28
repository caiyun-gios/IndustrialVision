
cmake_minimum_required(VERSION 3.16)#指定最低CMake版本

project(IndustrialVision
    VERSION 0.1.0
    LANGUAGES CXX
)                   #定义工程名称、版本、语言

# C++17，set是设置构建参数
set(CMAKE_CXX_STANDARD 17)          
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compilation database
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies
find_package(OpenCV 4 REQUIRED COMPONENTS core) #find_package：查找第三方依赖
find_package(Threads REQUIRED)  

# Executable
add_executable(vision_app       #add_executable：定义可执行程序
    apps/main.cpp
)

# Header directories，设置头文件搜索路径
target_include_directories(vision_app           
    PRIVATE
    ${OpenCV_INCLUDE_DIRS}
)

# Link libraries，链接第三方库
target_link_libraries(vision_app
    PRIVATE
    ${OpenCV_LIBS}
    Threads::Threads
)

# Compiler warnings，设置编译器选项
target_compile_options(vision_app
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)