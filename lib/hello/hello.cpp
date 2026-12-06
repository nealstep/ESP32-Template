#include "hello.hpp"

#include "top.hpp"

#ifdef ARDUINO
#ifndef ARDUINO_ARCH_ESP32
#error "Not Supported"
#endif  // !ARDUINO_ARCH_ESP32
#include "m5_inc.hpp"
#else  // !ARDUINO
#include <iostream>
#include "native/n_utils.hpp"
#endif  // ARDUINO !ARDUINO

#include "static/constants.hpp"

void hello_setup() {
#ifdef QEMU
    delay(Delays::medium);
#endif  // QEMU

#ifdef ARDUINO
    Serial.begin(115200);
#endif  // ARDUINO
    // startup message
    delay(Delays::tiny);

    // do m5 config setup
#ifdef IS_M5
    // NOLINTNEXTLINE(readability-static-accessed-through-instance)
    auto cfg = M5.config();
    M5.begin(cfg);
#endif  // IS_M5
}

void hello_loop() {
#ifdef MAX_TIME
    static const auto end_time = time(NULL) + MAX_TIME;
#endif  // MAX_TIME
#ifdef IS_M5
    updateM5();
#endif  // IS_M5

    delay(Delays::longer);

#ifdef MAX_TIME
    if (end_time < time(NULL)) {
        // don't time out in unit testing
#ifndef PIO_UNIT_TESTING
        die(Names::looped_out);
#endif  // PIO_UNIT_TESTING
    }
#endif  // MAX_TIME
#ifdef PIO_UNIT_TESTING
    die(Names::unit_testing);
#endif

    #ifdef ARDUINO
    Serial.println(Names::looped);
    #else  // !ARDUINO
    std::cout << Names::looped << std::endl;
    #endif  // ARDUINO !ARDUINO
}
