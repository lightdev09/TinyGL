cmake_minimum_required(VERSION 3.20)

project(TinyGL VERSION 0.1.0 LANGUAGES C CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(TINYGL_DEFAULT_EXAMPLES ON)
else()
    set(TINYGL_DEFAULT_EXAMPLES OFF)
endif()

option(TINYGL_BUILD_EXAMPLES "Build TinyGL examples" ${TINYGL_DEFAULT_EXAMPLES})

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

find_package(OpenGL REQUIRED)

add_library(TinyGL STATIC
    src/shader.cpp
    src/gl_utils.cpp
    src/batcher.cpp
    src/renderer.cpp
    src/shapes.cpp
    src/color.cpp
    src/texture.cpp
    third_party/glad/src/glad.c
    third_party/image/stb_image.cpp
)
add_library(TinyGL::TinyGL ALIAS TinyGL)

set_target_properties(TinyGL PROPERTIES
    DEBUG_POSTFIX "d"
)

target_include_directories(TinyGL
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/third_party/glm>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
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
    target_link_libraries(triangle PRIVATE TinyGL::TinyGL glfw)

    add_executable(quad examples/quad/quad.cpp)
    target_link_libraries(quad PRIVATE TinyGL::TinyGL glfw)

    add_executable(textures examples/textures/textures.cpp)
    target_link_libraries(textures PRIVATE TinyGL::TinyGL glfw)
    add_custom_command(TARGET textures POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/examples/textures/res
            $<TARGET_FILE_DIR:textures>/res
    )
endif()

# Install & Release Packaging
install(TARGETS TinyGL
    EXPORT TinyGLTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/third_party/glm/glm
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT TinyGLTargets
    FILE TinyGLTargets.cmake
    NAMESPACE TinyGL::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/TinyGL
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/TinyGLConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/TinyGLConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/TinyGL
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/TinyGLConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/TinyGLConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/TinyGLConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/TinyGL
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE" DESTINATION .)
endif()