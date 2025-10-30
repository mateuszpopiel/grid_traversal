set(lib grid_factory)
add_library(${lib} STATIC src/grid_factory.cpp)
target_include_directories(${lib} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${lib} PRIVATE grid)
