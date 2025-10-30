set(lib grid)
add_library(${lib} STATIC src/grid.cpp)
target_include_directories(${lib} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
