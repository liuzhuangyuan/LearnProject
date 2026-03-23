# 指定cmake的最低版本
cmake_minimum_required(VERSION 3.24)

# 设置一个项目
# 项目名称：LearnPro
# 项目版本：1.0
# 项目语言：c++
project(LearnPro VERSION 1.0
        DESCRIPTION "Learning is an endless journey."
        LANGUAGES CXX)

# 生成可执行文件
# 生成的可执行文件名：LearnProApp（可以和项目名不一样）
# 后续是项目源文件的列表
add_executable(LearnProApp main.cpp)

# 生成库
# 生成的库文件名：LearnProApp（可以和项目名不一样）
# 库类型：库的类型，可以是 STATIC,SHARED, 或者MODULE
# 后续是项目源文件的列表
# add_executable(LearnProLib STATIC main.cpp)