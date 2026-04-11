#include "viberg/viberg.hpp"

#include <fmt/core.h>

namespace viberg {

auto greet(std::string_view name) -> std::string {
    return fmt::format("Hello, {}!", name);
}

} // namespace viberg
