# plox_tree

add_library(plox_tree src/interpreter.cpp)

target_include_directories(plox_tree INTERFACE
	PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
	PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(plox_tree PUBLIC cxx_std_20)