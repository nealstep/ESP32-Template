#pragma once

#include <string_view>

#include "top.hpp"

auto die(std::string_view where) -> void;

#ifdef IS_M5
auto updateM5() -> void;
#endif  // IS_M5
