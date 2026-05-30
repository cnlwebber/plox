add_library(plox_core
	"src/scanner.cpp"
	"src/value.cpp"
	"src/token.cpp" )

target_include_directories(plox_core PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(plox_core PUBLIC cxx_std_20)