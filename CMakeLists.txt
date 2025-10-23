# 1. 设置 CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 2. 设置项目名称
project(AST VERSION 1.0)

# 3. 设置 C++ 标准为 C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 4. (已修正) 全局添加头文件目录
# 这会告诉 CMake 在 "include" 目录中查找 .h 文件
# 它不需要一个 "Target" 存在，所以不会报错
include_directories(include)

# 5. 自动查找所有在 "src" 目录下的源文件 (.cpp)
aux_source_directory(src PROJECT_SOURCES)

# 6. 创建可执行文件
# 它会使用上面第 4 步和第 5 步找到的所有信息
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})
