#pragma once

#include <string_view>

#include "top.hpp"

using namespace std::string_view_literals;

namespace Delays {
    inline constexpr uint16_t startup = 2000;
    inline constexpr uint16_t longer = 1000;
    inline constexpr uint16_t medium = 250;
    inline constexpr uint16_t tiny = 5;
}  // namespace Delays

namespace Formats {
    inline constexpr auto data = "Data {}: {}"sv;
    inline constexpr auto died = "Died: {}"sv;
}  // namespace Formats

namespace Names {
    inline constexpr auto looped = "Looped"sv;
    inline constexpr auto looped_out = "Looped Out"sv;
    inline constexpr auto unit_testing = "Unit Testing"sv;
    inline constexpr auto starting = "Starting"sv;
    inline constexpr auto started = "Started"sv;
    inline constexpr auto git_version = "Git Version"sv;
    inline constexpr auto firmware_version = "Firmware Version"sv;
    inline constexpr auto build_time = "Build Time"sv;
}  // namespace Names
