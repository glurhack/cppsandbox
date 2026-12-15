
add_executable(sandbox_test hello_test.cpp)

target_link_libraries(sandbox_test PRIVATE
  sandbox_lib
  sandbox_options
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(sandbox_test)

