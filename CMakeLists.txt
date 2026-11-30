cmake_minimum_required(VERSION 3.20)

project(TinyGL LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

if(TARGET glfw)
    set(GLFW_TARGET glfw)
elseif(TARGET glfw3::glfw)
    set(GLFW_TARGET glfw3::glfw)
else()
    message(FATAL_ERROR "The glfw3 package did not provide a known GLFW target.")
endif()

add_executable(TinyGL
    src/main.cpp
)

target_compile_features(TinyGL PRIVATE cxx_std_20)
target_link_libraries(TinyGL PRIVATE
    ${GLFW_TARGET}
    glad::glad
    OpenGL::GL
)
