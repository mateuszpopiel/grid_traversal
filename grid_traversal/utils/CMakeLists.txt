set(lib utils)
add_library(${lib} src/path_utils.cpp)
target_include_directories(${lib} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${lib} PRIVATE grid)
