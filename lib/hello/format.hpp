#pragma once

#ifdef ARDUINO
#ifdef ARDUINO_ARCH_ESP32
#include <fmt/core.h>

using fmt::format;
#endif  // ARDUINO_ARCH_ESP32
#else   // !ARDUINO
#include <format>

using std::format;
#endif  // ARDUINO !ARDUINO
