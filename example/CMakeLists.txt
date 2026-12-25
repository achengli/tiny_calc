add_executable(tiny_calc_repl repl.c)
target_link_libraries(tiny_calc_repl PRIVATE tiny_calc)

add_executable(tiny_calc_cli cli.c)
target_link_libraries(tiny_calc_cli PRIVATE tiny_calc)
