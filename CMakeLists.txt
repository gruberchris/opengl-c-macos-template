# 3.25 matches the companion C++ templates; C23 (c_std_23) needs only 3.21+
cmake_minimum_required(VERSION 3.25)
project(OpenGLTemplate VERSION 1.0 LANGUAGES C)

# Target arm64 on macOS (Apple Silicon)
if(APPLE AND NOT CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES arm64)
endif()

# Set C23 standard
if(MSVC)
    # MSVC has no /std:c23 mode yet, so CMake cannot request C23 from it.
    # /std:clatest enables MSVC's C23 features as they land.
    set(PROJECT_C_STANDARD_FLAG /std:clatest)
else()
    set(CMAKE_C_STANDARD 23)
    set(CMAKE_C_STANDARD_REQUIRED ON)
endif()
set(CMAKE_C_EXTENSIONS OFF)

# Compiler warnings (applied to our targets only, not third-party code)
if(MSVC)
    set(PROJECT_WARNING_FLAGS /W4)
else()
    set(PROJECT_WARNING_FLAGS -Wall -Wextra -Wpedantic)
endif()

# GLFW options (disable extras we don't need)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
if(UNIX AND NOT APPLE)
    # Build both backends; GLFW selects at runtime (override with GLFW_PLATFORM env var)
    set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE)
    set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
endif()

# Add subdirectories for dependencies
add_subdirectory(external/glfw)

# GLAD library
add_library(glad STATIC
    external/glad/src/gl.c
    external/glad/include/glad/gl.h
)
target_include_directories(glad PUBLIC external/glad/include)

# cglm (header-only)
add_library(cglm INTERFACE)
target_include_directories(cglm SYSTEM INTERFACE external/cglm/include)

# STB_image (header-only)
add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE external/stb)

# Engine library (our reusable resource-owning wrappers)
add_library(engine STATIC
    src/Shader.c
    src/Mesh.c
    src/Texture.c
    src/Camera.c
)

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    external/glfw/include
)

target_link_libraries(engine PUBLIC
    glad
    glfw
    cglm
    stb
)

# PUBLIC so executables linking engine also compile with the right standard on MSVC
target_compile_options(engine PUBLIC ${PROJECT_C_STANDARD_FLAG})
target_compile_options(engine PRIVATE ${PROJECT_WARNING_FLAGS})

# Link math library on Unix (cglm uses libm)
find_library(MATH_LIBRARY m)
if(MATH_LIBRARY)
    target_link_libraries(engine PUBLIC ${MATH_LIBRARY})
endif()

# Main executable
add_executable(demo
    src/main.c
)

target_link_libraries(demo PRIVATE engine)
target_compile_options(demo PRIVATE ${PROJECT_WARNING_FLAGS})

# Copy shaders to build directory
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR})

# Platform-specific settings
if(WIN32)
    # Windows: No special flags needed
    set_property(TARGET demo PROPERTY WIN32_EXECUTABLE FALSE)
else()
    # macOS/Linux: Link OpenGL (the OpenGL framework on macOS, libGL on Linux)
    find_package(OpenGL REQUIRED)
    target_link_libraries(demo PRIVATE OpenGL::GL ${CMAKE_DL_LIBS})
endif()

# Installation
install(TARGETS demo DESTINATION bin)
install(DIRECTORY shaders/ DESTINATION bin/shaders)
