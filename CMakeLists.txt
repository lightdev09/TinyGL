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

add_library(TinyGL STATIC
    src/shader.cpp
    src/gl_utils.cpp
    src/batcher.cpp
    src/renderer.cpp
)

target_include_directories(TinyGL PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(TinyGL PUBLIC cxx_std_20)
target_link_libraries(TinyGL PUBLIC
    ${GLFW_TARGET}
    glad::glad
    OpenGL::GL
)

add_executable(triangle
    examples/triangle/triangle.cpp
)

target_link_libraries(triangle PRIVATE TinyGL)
target_compile_definitions(triangle PRIVATE
    TRIANGLE_RES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/examples/triangle/res"
)

add_custom_command(TARGET triangle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/triangle/res
        $<TARGET_FILE_DIR:triangle>/res
)

enable_testing()
add_executable(batcher_test
    tests/batcher_test.cpp
)
target_link_libraries(batcher_test PRIVATE TinyGL)
add_test(NAME batcher_test COMMAND batcher_test WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
