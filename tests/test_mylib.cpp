#include "mylib/mylib.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("greet returns formatted string", "[mylib]") {
    REQUIRE(mylib::greet("world") == "Hello, world!");
    REQUIRE(mylib::greet("C++") == "Hello, C++!");
}

TEST_CASE("greet handles empty name", "[mylib]") {
    REQUIRE(mylib::greet("") == "Hello, !");
}
