include(GoogleTest)

add_executable(test_number_parsing test_number_parsing.cpp)

target_link_libraries(test_number_parsing PRIVATE 
    cjson_lib 
    GTest::gtest_main
)

gtest_discover_tests(test_number_parsing)