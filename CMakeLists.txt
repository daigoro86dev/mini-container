cmake_minimum_required(VERSION 3.15)
project(MiniContainer LANGUAGES CXX)

# ================================
# Compiler and standard settings
# ================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Recommended warning flags (optional but useful for learning)
if (MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ================================
# Project structure
# ================================
# Header files live in include/
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files live in src/
file(GLOB SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp)

# ================================
# Target definition
# ================================
add_executable(minicontainer ${SOURCES})

# ================================
# Output directories
# ================================
set_target_properties(minicontainer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build/bin
    ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build/lib
    LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build/lib
)

# ================================
# Display summary
# ================================
message(STATUS "Configured MiniContainer")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Source files: ${SOURCES}")
