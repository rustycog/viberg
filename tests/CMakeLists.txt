find_package(Catch2 3 REQUIRED)

add_executable(tests test_mylib.cpp)

target_link_libraries(tests
  PRIVATE
    myproject::mylib
    Catch2::Catch2WithMain
)

# Auto-discover Catch2 TEST_CASEs and register with CTest
include(CTest)
include(Catch)
catch_discover_tests(tests)
