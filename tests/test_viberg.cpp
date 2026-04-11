#include "viberg/viberg.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("greet returns formatted string", "[viberg]") {
    REQUIRE(viberg::greet("world") == "Hello, world!");
    REQUIRE(viberg::greet("C++") == "Hello, C++!");
}

TEST_CASE("greet handles empty name", "[viberg]") {
    REQUIRE(viberg::greet("") == "Hello, !");
}
