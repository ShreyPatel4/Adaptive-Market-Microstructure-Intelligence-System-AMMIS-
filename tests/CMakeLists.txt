add_executable(ammis_tests
  test_queue.cpp
)

target_link_libraries(ammis_tests
  PRIVATE
    ammis_core
    GTest::gtest_main
)

ammis_set_project_warnings(ammis_tests)
ammis_configure_pgo(ammis_tests)

include(GoogleTest)
gtest_discover_tests(ammis_tests)
