add_executable(easing_tests test_easing.cpp)
target_link_libraries(easing_tests PRIVATE easing_native)
add_test(NAME easing_regression COMMAND easing_tests)
