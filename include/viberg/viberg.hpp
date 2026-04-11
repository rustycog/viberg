#pragma once

#include <string_view>

namespace viberg {

/// Returns a greeting string.
[[nodiscard]] auto greet(std::string_view name) -> std::string;

} // namespace viberg
