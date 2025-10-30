set(lib managers)
add_library(${lib} STATIC src/grid_traversal_manager.cpp)
target_include_directories(${lib} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${lib} PRIVATE
  algorithms
  grid
  grid_factory
)
