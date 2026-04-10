cmake_minimum_required(VERSION 4.1)
project(rsa)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)

add_subdirectory(glfw)

add_executable(rsa
        main.cpp

        imgui/imgui.cpp
        imgui/imgui_draw.cpp
        imgui/imgui_tables.cpp
        imgui/imgui_widgets.cpp
        imgui/imgui_demo.cpp

        imgui/imgui_impl_glfw.cpp
        imgui/imgui_impl_opengl3.cpp
)

target_include_directories(rsa PRIVATE
        imgui
        glfw/include
)

target_link_libraries(rsa
        glfw
        OpenGL::GL
)