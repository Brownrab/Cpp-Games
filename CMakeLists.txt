cmake_minimum_required(VERSION 3.16)
project(RaylibArcade LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Raylib
find_library(RAYLIB_LIB raylib)
if(NOT RAYLIB_LIB)
    message(FATAL_ERROR "Raylib not found. Install raylib-devel (Fedora) or equivalent.")
endif()

# Include directories
include_directories(include)

# Source files
file(GLOB_RECURSE SRCS
    src/*.cpp
    src/Core/*.cpp
    src/Games/*.cpp
)

# Executable
add_executable(arcade ${SRCS})
target_link_libraries(arcade ${RAYLIB_LIB} m pthread dl rt)

# Output directory
set_target_properties(arcade PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

# Clean target
add_custom_target(clean_all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}
    COMMENT "Cleaning build directory"
)
