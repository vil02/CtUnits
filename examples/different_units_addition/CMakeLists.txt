set(example_name different_units_addition)

add_regular_executable(${example_name}.cpp)

add_test(NAME test_output_${example_name} COMMAND ${example_name})
set_tests_properties(
    test_output_${example_name}
    PROPERTIES PASS_REGULAR_EXPRESSION
    "123 inches cannot be added to 321 meters; 321 \\+ 100 = 421 meters")
