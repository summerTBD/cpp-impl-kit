cmake_minimum_required(VERSION 3.16)
project(hhl_kit VERSION 0.1.0 LANGUAGES CXX)

# 静态库（头文件目录 + 源码）
add_library(hhl_kit STATIC
    src/str_convert.cpp
)
target_include_directories(hhl_kit PUBLIC include)
target_compile_features(hhl_kit PUBLIC cxx_std_17)

# 示例程序
option(HHL_KIT_BUILD_EXAMPLES "Build example programs" OFF)

if(HHL_KIT_BUILD_EXAMPLES)
    add_executable(str_to_int examples/str_to_int.cpp)
    target_link_libraries(str_to_int PRIVATE hhl_kit)

    add_executable(str_to_double examples/str_to_double.cpp)
    target_link_libraries(str_to_double PRIVATE hhl_kit)
endif()
