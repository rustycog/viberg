#include "mylib/mylib.hpp"

#include <spdlog/spdlog.h>

int main() {
    spdlog::info("{}", mylib::greet("world"));
    return 0;
}
