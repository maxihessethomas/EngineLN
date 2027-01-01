cmake_minimum_required(VERSION 3.20)
project(EngineLN LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 3.3 REQUIRED)
find_package(PkgConfig REQUIRED)

add_executable(EngineLN
    main.cpp
    src/renderer/hardware/window/GLFW/GLFW.cpp
    # EngineLN.cpp
    /usr/local/lib/glad.c
)

target_compile_features(EngineLN PRIVATE cxx_std_20)

target_include_directories(EngineLN PRIVATE
    /opt/homebrew/include
    /usr/local/include
    include
)

target_link_directories(EngineLN PRIVATE
    /opt/homebrew/lib
    /usr/local/lib
)

target_link_libraries(EngineLN PRIVATE
    glfw
    "-framework OpenGL"
    enet
)

target_link_options(EngineLN PRIVATE
    -fsanitize=address
)

target_compile_options(EngineLN PRIVATE
    -w
    -g
    -O0
    -fsanitize=address
    -fno-omit-frame-pointer
)
