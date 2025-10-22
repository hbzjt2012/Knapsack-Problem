# 最低CMake版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称与语言
project(MergingSortingKnapsack LANGUAGES CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Windows MinGW 特定设置
if(WIN32 AND MINGW)
    # 静态链接运行时库
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++ -Wl,-Bstatic -lstdc++ -lpthread -Wl,-Bdynamic")
endif()

# 添加可执行文件
add_executable(MergingSortingKnapsack MergingAndSorting_Knapsack.cpp)
add_executable(Main main.cpp)

# 设置编译类型
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)  # 改为 Debug 方便调试
endif()

# 为 GCC/Clang/MinGW 添加选项
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(MergingSortingKnapsack PRIVATE -Wall -Wextra -O0 -g)
    target_compile_options(Main PRIVATE -Wall -Wextra -O0 -g)
    
    # 添加控制台窗口标志
    if(WIN32)
        target_link_options(MergingSortingKnapsack PRIVATE -mconsole)
        target_link_options(Main PRIVATE -mconsole)
    endif()
endif()

# 为 MSVC 添加警告
if(MSVC)
    target_compile_options(MergingSortingKnapsack PRIVATE /W4 /Od)
    target_compile_options(Main PRIVATE /W4 /Od)
endif()

# 打印调试信息
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Compiler Path: ${CMAKE_CXX_COMPILER}")