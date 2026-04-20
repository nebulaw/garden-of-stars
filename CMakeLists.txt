cmake_minimum_required(VERSION 3.25)

project(garden_of_stars
    VERSION 0.1.0
    DESCRIPTION "Garden of Stars - real-time graphics playground"
    LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(GOS_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include/glad/glad.h")
    message(FATAL_ERROR "GLAD headers not found. Vendor GLAD into external/glad before configuring.")
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/src/glad.c")
    message(FATAL_ERROR "GLAD source not found. Vendor GLAD into external/glad before configuring.")
endif()

add_executable(garden_of_stars
    src/main.cpp
    src/Application.cpp
    src/Shader.cpp
    src/Camera.cpp
    src/Window.cpp
    src/Time.cpp
)

set_target_properties(garden_of_stars PROPERTIES OUTPUT_NAME "gos")

target_include_directories(garden_of_stars
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
)

target_sources(garden_of_stars
    PRIVATE
        external/glad/src/glad.c
)

target_link_libraries(garden_of_stars
    PRIVATE
        OpenGL::GL
        glfw
        glm::glm
)

target_compile_definitions(garden_of_stars
    PRIVATE
        GOS_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets"
)

if(APPLE)
    target_link_libraries(garden_of_stars PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(garden_of_stars PRIVATE -Wall -Wextra -Wpedantic)
    if(GOS_WARNINGS_AS_ERRORS)
        target_compile_options(garden_of_stars PRIVATE -Werror)
    endif()
elseif(MSVC)
    target_compile_options(garden_of_stars PRIVATE /W4)
    if(GOS_WARNINGS_AS_ERRORS)
        target_compile_options(garden_of_stars PRIVATE /WX)
    endif()
endif()
