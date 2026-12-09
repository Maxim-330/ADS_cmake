create_executable_project(AllTests)
target_link_libraries(AllTests gtest gtest_main)
add_test(NAME AllTests COMMAND AllTests)
add_executable(test_calculator 
    test_calculator.cpp 
    ../lab_calculator/Expression.cpp
    ../lab_calculator/Parser.cpp
    ../lab_calculator/MathFunctions.cpp
)