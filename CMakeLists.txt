cmake_minimum_required(VERSION 3.12.0)
project(miengine VERSION 1.0.0)
cmake_policy(SET CMP0072 NEW)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)

add_subdirectory(dependencies/GLFW)

add_executable(miengine
    src/config.h
    src/config.cpp
    src/main.cpp 
    src/glad.c
    src/factories/factory.cpp
    src/systems/camera_system.cpp
    src/systems/motion_system.cpp
    src/systems/render_system.cpp
    src/view/shader.cpp
    src/controller/app.cpp
)

target_include_directories(miengine
    PRIVATE
    dependencies 
)

target_link_libraries(miengine
    glfw
    OpenGL::GL 
)