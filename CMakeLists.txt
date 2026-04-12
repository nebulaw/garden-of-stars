cmake_minimum_required(VERSION 3.25)

project(aleph
    VERSION 0.1.0
    DESCRIPTION "The Aleph - real-time volumetric simulation scaffold"
    LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ALEPH_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include/glad/glad.h")
    message(FATAL_ERROR "GLAD headers not found. Vendor GLAD into external/glad before configuring.")
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/src/glad.c")
    message(FATAL_ERROR "GLAD source not found. Vendor GLAD into external/glad before configuring.")
endif()

add_executable(aleph
    src/main.cpp
    src/app/Application.cpp
    src/core/FileIO.cpp
    src/core/Log.cpp
    src/core/Time.cpp
    src/graphics/Camera.cpp
    src/graphics/Framebuffer.cpp
    src/graphics/FullscreenPass.cpp
    src/graphics/Mesh.cpp
    src/graphics/Program.cpp
    src/graphics/Shader.cpp
    src/scene/ChamberGenerator.cpp
)

target_include_directories(aleph
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
)

target_sources(aleph
    PRIVATE
        external/glad/src/glad.c
)

target_link_libraries(aleph
    PRIVATE
        OpenGL::GL
        glfw
        glm::glm
)

target_compile_definitions(aleph
    PRIVATE
        ALEPH_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets"
)

if(APPLE)
    target_link_libraries(aleph PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(aleph PRIVATE -Wall -Wextra -Wpedantic)
    if(ALEPH_WARNINGS_AS_ERRORS)
        target_compile_options(aleph PRIVATE -Werror)
    endif()
elseif(MSVC)
    target_compile_options(aleph PRIVATE /W4)
    if(ALEPH_WARNINGS_AS_ERRORS)
        target_compile_options(aleph PRIVATE /WX)
    endif()
endif()
