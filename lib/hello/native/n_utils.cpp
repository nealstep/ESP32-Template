#include "n_utils.hpp"

#ifndef ARDUINO

#include <chrono>
#include <thread>

// impleement pretend preference
auto delay(uint32_t tms) -> void {  // NOLINT(cert-dcl58-cpp)
    std::this_thread::sleep_for(std::chrono::milliseconds(tms));
}

#endif  // !ARDUINO
