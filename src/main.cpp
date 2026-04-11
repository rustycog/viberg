#include "viberg/viberg.hpp"

#include <spdlog/spdlog.h>

int main() {
    spdlog::info("{}", viberg::greet("world"));
    return 0;
}
