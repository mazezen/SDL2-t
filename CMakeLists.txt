cmake_minimum_required(VERSION 3.24) # 指定最低 CMake 版本要求
project(SDL2-t VERSION 1.0 LANGUAGES C CXX)   # 定义项目名称和版本号, 显式启用 C 和 C++

set(CMAKE_C_STANDARD  11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# 1. 拉取或查找 SDL2
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY    https://github.com/libsdl-org/SDL.git
    GIT_TAG           SDL2
    GIT_SHALLOW       TRUE # 浅克隆，大幅加快首次拉取速度
    FIND_PACKAGE_ARGS CONFIG QUIET # 优先查找本机已安装的 SDL2，找不到再从 GitHub 拉取
)
FetchContent_MakeAvailable(SDL2)

# 2. 拉取或查找 SDL2_image (关闭重型第三方子模块, 保留常用的 PNG/JPG 支持)
set(SDL2IMAGE_VENDORED OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_WEBP OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SDL2_image
    GIT_REPOSITORY    https://github.com/libsdl-org/SDL_image.git
    GIT_TAG           SDL2
    GIT_SHALLOW       TRUE
    FIND_PACKAGE_ARGS CONFIG QUIET
)
FetchContent_MakeAvailable(SDL2_image)

# 3. 拉取或查找 SDL2_ttf 
set(SDL2TTF_VENDORED ON CACHE BOOL "" FORCE) # 自动使用内置 FreeType，防止本机缺少依赖报错
set(SDL2TTF_HARFBUZZ OFF CACHE BOOL "" FORCE) # 关闭 HarfBuzz 排版，加快编译
FetchContent_Declare(
    SDL2_ttf
    GIT_REPOSITORY    https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG           SDL2
    GIT_SHALLOW       TRUE
    FIND_PACKAGE_ARGS CONFIG QUIET
)
FetchContent_MakeAvailable(SDL2_ttf)

# 4. 扫描示例源码
file(GLOB EXAMPLE_SOURCES CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/*.c"
)

# 为每个 .cpp 文件生成一个同名的独立可执行程序
foreach(SOURCE_FILE ${EXAMPLE_SOURCES})
    # 提取不带后缀的文件名作为目标名 例如 setup_window.cpp -> setup_window）
    get_filename_component(TARGET_NAME ${SOURCE_FILE} NAME_WE)

    add_executable(${TARGET_NAME} ${SOURCE_FILE})

    # 同时链接 SDL2 和 SDL2_image
    target_link_libraries(${TARGET_NAME} PRIVATE 
        SDL2::SDL2
        SDL2_image::SDL2_image
        SDL2_ttf::SDL2_ttf
    )

    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Content")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/Content"
            "$<TARGET_FILE_DIR:${TARGET_NAME}>/Content" 
    )
    endif()
endforeach()
