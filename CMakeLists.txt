cmake_minimum_required(VERSION 4.3)
project(GL_ray)

set(CMAKE_CXX_STANDARD 23)
set(VENDOR_DIR "/home/l/vendor")
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)

add_executable(GL_ray main.cpp glad.c)

target_link_libraries(GL_ray ${GLFW_LIBRARIES})
target_include_directories(GL_ray PRIVATE
        ${GLFW_INCLUDE_DIR}
        ${VENDOR_DIR}/glad/include
        ${CMAKE_SOURCE_DIR}/include
        ${VENDOR_DIR}/imgui/
        ${VENDOR_DIR}/imgui/backends/
        ${VENDOR_DIR}/glm
)