cmake_minimum_required(VERSION 3.20)
project(SpectraEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Fetch Dependencies
include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.8
)

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
    VulkanHeaders
    GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
    GIT_TAG v1.3.268
)
FetchContent_MakeAvailable(VulkanHeaders)

# Add Source
add_subdirectory(Source)

# Shaders
set(SHADER_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Source/Shaders")
set(SHADER_BINARY_DIR "${CMAKE_BINARY_DIR}/bin/Shaders")
file(MAKE_DIRECTORY ${SHADER_BINARY_DIR})

find_program(GLSLC_EXECUTABLE glslc REQUIRED)

function(compile_shader input_file output_file)
    add_custom_command(
        OUTPUT ${output_file}
        COMMAND ${GLSLC_EXECUTABLE} ${input_file} -o ${output_file}
        DEPENDS ${input_file}
        COMMENT "Compiling shader ${input_file} to ${output_file}"
    )
endfunction()

compile_shader(${SHADER_SOURCE_DIR}/triangle.vert ${SHADER_BINARY_DIR}/triangle.vert.spv)
compile_shader(${SHADER_SOURCE_DIR}/triangle.frag ${SHADER_BINARY_DIR}/triangle.frag.spv)

add_custom_target(Shaders ALL DEPENDS 
    ${SHADER_BINARY_DIR}/triangle.vert.spv
    ${SHADER_BINARY_DIR}/triangle.frag.spv
)
add_dependencies(SpectraLauncher Shaders)
