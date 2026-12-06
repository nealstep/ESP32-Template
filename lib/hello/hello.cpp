#include "hello.hpp"

#include "top.hpp"

#ifdef ARDUINO
#ifndef ARDUINO_ARCH_ESP32
#error "Not Supported"
#endif  // !ARDUINO_ARCH_ESP32
#include "m5_inc.hpp"
#else  // !ARDUINO
#include <cstdlib>
#include <iostream>

#include "native/n_utils.hpp"
#endif  // ARDUINO !ARDUINO

#include "comms/comm.hpp"
#include "format.hpp"
#include "static/constants.hpp"
#include "utils/utils.hpp"
#include "version.h"

void hello_setup() {
#ifdef QEMU
    delay(Delays::medium);
#endif  // QEMU

    // startup message
    (void)Comm::get().init();
    (void)emit(Names::starting, true);
    (void)emit(format(Formats::data, Names::git_version, E32M_GIT_VERSION),
               true);
    (void)emit(
        format(Formats::data, Names::firmware_version, E32M_FIRMWARE_VERSION),
        true);
    (void)emit(format(Formats::data, Names::build_time, E32M_DATETIME_VERSION),
               true);

    // do m5 config setup
#ifdef IS_M5
    // NOLINTNEXTLINE(readability-static-accessed-through-instance)
    auto cfg = M5.config();
    M5.begin(cfg);
#endif  // IS_M5

    (void)Comm::get().emit(Names::started, true);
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

    (void)Comm::get().emit(Names::looped, true);
}
