# PLOX_CLI

add_executable(plox_cli src/main.cpp)
target_link_libraries(plox_cli PRIVATE plox_core)

set_target_properties(plox_cli PROPERTIES OUTPUT_NAME plox)