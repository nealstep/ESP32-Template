#ifdef ARDUINO
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include <Arduino.h>
#pragma GCC diagnostic pop
#else  // !ARDUINO
#include <iostream>
#endif  // ARDUINO !ARDUINO

#include "hello.hpp"

#ifndef ARDUINO
#ifndef PIO_UNIT_TESTING
auto setup() -> void;
auto loop() -> void;
#endif  // !PIO_UNIT_TESTING
#endif  // !ARDUINO

auto setup() -> void {
    hello_setup();
}

auto loop() -> void {
    hello_loop();
}

#ifndef ARDUINO
#ifndef PIO_UNIT_TESTING

auto main() -> int {
#if defined(__SANITIZE_ADDRESS__)
    std::cout << "ASan is enabled (GCC)!" << std::endl;
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
    std::cout << "ASan is enabled (Clang)!" << std::endl;
#else
    std::cout << "ASan is NOT enabled." << std::endl;
#endif
#else
    std::cout << "ASan is NOT enabled." << std::endl;
#endif
    setup();
    while (true) {
        loop();
    }
    return 0;
}

#endif  // !PIO_UNIT_TESTING
#endif  // !ARDUINO
