set(lib algorithms)
add_library(${lib} src/a_star.cpp src/breadth_first_search.cpp src/depth_first_search.cpp)
target_include_directories(${lib} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${lib} PRIVATE grid)
