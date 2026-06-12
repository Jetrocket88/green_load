add_executable(green_load_tests test_main.cpp)
target_link_libraries(green_load_tests PRIVATE green_load::green_load)
add_test(NAME green_load_tests COMMAND green_load_tests)
