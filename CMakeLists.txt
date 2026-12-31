cmake_minimum_required(VERSION 3.24) # 指定最低 CMake 版本要求
project(SDL2-t VERSION 1.0)   # 定义项目名称和版本号

# 设置 C++ 标准为 C++17，并设为强制要求
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        SDL2
    GIT_SHALLOW    TRUE # 浅克隆，大幅加快首次拉取速度
    FIND_PACKAGE_ARGS CONFIG QUIET # 优先查找本机已安装的 SDL2，找不到再从 GitHub 拉取
)
FetchContent_MakeAvailable(SDL2)

file(GLOB EXAMPLE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Examples/*.cpp")

# 为每个 .cpp 文件生成一个同名的独立可执行程序
foreach(SOURCE_FILE ${EXAMPLE_SOURCES})
    # 提取不带后缀的文件名作为目标名 例如 setup_window.cpp -> setup_window）
    get_filename_component(TARGET_NAME ${SOURCE_FILE} NAME_WE)

    add_executable(${TARGET_NAME} ${SOURCE_FILE})
    target_link_libraries(${TARGET_NAME} PRIVATE SDL2::SDL2)
endforeach()
