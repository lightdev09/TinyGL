cmake_minimum_required(VERSION 3.20)

project(TinyGL LANGUAGES C CXX)

option(TINYGL_BUILD_EXAMPLES "Build TinyGL examples" ON)

find_package(OpenGL REQUIRED)

add_library(TinyGL STATIC
    src/shader.cpp
    src/gl_utils.cpp
    src/batcher.cpp
    src/renderer.cpp
    src/shapes.cpp
    src/color.cpp
    third_party/glad/src/glad.c
    third_party/image/stb_image.cpp
)

target_include_directories(TinyGL
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/glm
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/glad/include
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/image
)

target_compile_features(TinyGL PUBLIC cxx_std_20)
target_link_libraries(TinyGL PUBLIC OpenGL::GL)

if(TINYGL_BUILD_EXAMPLES)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    add_subdirectory(third_party/glfw)

    add_executable(triangle examples/triangle/triangle.cpp)
    target_link_libraries(triangle PRIVATE TinyGL glfw)

    add_executable(quad examples/quad/quad.cpp)
    target_link_libraries(quad PRIVATE TinyGL glfw)
endif()
