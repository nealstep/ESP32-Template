#include "utils.hpp"

#ifndef ARDUINO
#include <cstdlib>
#include <iostream>
#endif  // !ARDUINO

#include "comms/out.hpp"
#include "format.hpp"
#include "m5_inc.hpp"
#include "static/constants.hpp"

auto die(std::string_view where) -> void {
    (void)emit(format(Formats::died, where), true);

#ifdef QEMU
    Serial.println("~~~~DONE~~~~");
#endif  //  QEMU

#ifndef PIO_UNIT_TESTING
#ifdef ARDUINO
    while (true) {
        delay(Delays::medium);
    }
#else   // !ARDUINO
    std::_Exit(0);
#endif  // ARDUINO !ARDUINO
#endif  // PIO_UNIT_TESTING
}

#ifdef IS_M5
// M5 updates, button handling etc may also go here
auto updateM5() -> void {
    M5.update();
}
#endif  // IS_M5
