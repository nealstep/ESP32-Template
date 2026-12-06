#include "n_utils.hpp"

#ifndef ARDUINO

#include <chrono>
#include <thread>

// impleement pretend preference
auto delay(uint32_t tms) -> void {
    std::this_thread::sleep_for(std::chrono::milliseconds(tms));
}

#endif  // !ARDUINO
