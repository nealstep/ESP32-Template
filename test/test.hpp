#pragma once

#ifdef ARDUINO
#ifdef ARDUINO_ARCH_ESP32
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include <Arduino.h>
#pragma GCC diagnostic pop
#include <fmt/core.h>

using fmt::format;
#endif  // ARDUINO_ARCH_ESP32
#else   // !ARDUINO
#include <cstdint>
#include <format>

using std::format;
#endif  // ARDUINO !ARDUINO

#include <unity.h>

#include "comms/out.hpp"
#include "static/constants.hpp"

using namespace std::string_literals;
using namespace std::string_view_literals;

template <typename T>
void test_singleton_traits() {
    TEST_ASSERT_FALSE(std::is_default_constructible_v<T>);
    TEST_ASSERT_FALSE(std::is_move_constructible_v<T>);
    TEST_ASSERT_FALSE(std::is_copy_constructible_v<T>);
    TEST_ASSERT_FALSE(std::is_copy_assignable_v<T>);
    TEST_ASSERT_FALSE(std::is_move_assignable_v<T>);
    TEST_ASSERT_FALSE(std::is_destructible_v<T>);
}
