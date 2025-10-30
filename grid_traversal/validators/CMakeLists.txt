set(lib validators)
add_library(${lib} STATIC src/input_validator.cpp)
target_include_directories(${lib} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
