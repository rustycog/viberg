#include "mylib/mylib.hpp"

#include <fmt/core.h>

namespace mylib {

auto greet(std::string_view name) -> std::string {
    return fmt::format("Hello, {}!", name);
}

} // namespace mylib
