cmake_minimum_required(VERSION 4.3)
project(GL_ray)

set(CMAKE_CXX_STANDARD 23)
set(VENDOR_DIR "/home/l/vendor")
set(IMGUI_DIR "/home/l/vendor/imgui")
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)

add_executable(GL_ray main.cpp glad.c
        include/controlGui.cpp
        include/controlGui.h
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
        ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
)

target_link_libraries(GL_ray ${GLFW_LIBRARIES})
target_include_directories(GL_ray PRIVATE
        ${GLFW_INCLUDE_DIR}
        ${VENDOR_DIR}/glad/include
        ${CMAKE_SOURCE_DIR}/include
        ${VENDOR_DIR}/imgui/
        ${VENDOR_DIR}/imgui/backends/
        ${VENDOR_DIR}/glm
)