cmake_minimum_required(VERSION 4.0)

set(PROJECT_NAME grid_traversal)
project(${PROJECT_NAME} VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

include(CheckCXXCompilerFlag)

include(CheckCXXCompilerFlag)

add_compile_options(
    -O3
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -Wconversion
    -Wsign-conversion
    -Wshadow
)

add_subdirectory(algorithms)
add_subdirectory(grid)
add_subdirectory(grid_factory)
add_subdirectory(managers)
add_subdirectory(utils)
add_subdirectory(validators)

add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PUBLIC
    grid
    grid_factory
    managers
    utils
    validators
)
