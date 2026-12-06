#pragma once

#include <string_view>

#include "top.hpp"

using namespace std::string_view_literals;

namespace Delays {
    inline constexpr uint16_t longer = 1000;
    inline constexpr uint16_t medium = 250;
    inline constexpr uint16_t tiny = 5;
}  // namespace Delays

namespace Names {
    inline constexpr auto looped = "Looped"sv;
    inline constexpr auto looped_out = "Looped Out"sv;
    inline constexpr auto unit_testing = "Unit Testing"sv;
}  // namespace Names
