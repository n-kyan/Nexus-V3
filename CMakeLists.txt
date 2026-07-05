cmake_minimum_required(VERSION 3.14)
project(Nexus CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)

# source files we need from Dear ImGui core
set(IMGUI_SRCS
    thirdparty/imgui/imgui.cpp
    thirdparty/imgui/imgui_draw.cpp
    thirdparty/imgui/imgui_tables.cpp
    thirdparty/imgui/imgui_widgets.cpp
    thirdparty/imgui/imgui_demo.cpp
)

# source files for the GLFW + Metal backend
set(IMGUI_BACKEND_SRCS
    thirdparty/imgui/backends/imgui_impl_glfw.cpp
    thirdparty/imgui/backends/imgui_impl_metal.mm
)

# Main application code
add_executable(Nexus
    src/main.mm
    src/app.cpp
    src/texture_loader.mm
    src/app_bootstrap.mm
    ${IMGUI_SRCS}
    ${IMGUI_BACKEND_SRCS}
)
target_compile_options(Nexus PRIVATE $<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>)

# Include directories
target_include_directories(Nexus PRIVATE 
    thirdparty/imgui
    thirdparty/imgui/backends
)

# Link Apple Frameworks and GLFW
find_library(METAL_FRAMEWORK Metal REQUIRED)
find_library(QUARTZ_FRAMEWORK QuartzCore REQUIRED)
find_library(COCOA_FRAMEWORK Cocoa REQUIRED)
find_library(IMAGEIO_FRAMEWORK ImageIO REQUIRED)
find_library(COREGRAPHICS_FRAMEWORK CoreGraphics REQUIRED)

target_link_libraries(Nexus PRIVATE
    glfw
    ${METAL_FRAMEWORK}
    ${QUARTZ_FRAMEWORK}
    ${COCOA_FRAMEWORK}
    ${IMAGEIO_FRAMEWORK}
    ${COREGRAPHICS_FRAMEWORK}
)