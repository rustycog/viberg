#pragma once

#include <string_view>

namespace mylib {

/// Returns a greeting string.
[[nodiscard]] auto greet(std::string_view name) -> std::string;

} // namespace mylib
