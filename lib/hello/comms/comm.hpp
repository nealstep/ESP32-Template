#pragma once

#ifdef ARDUINO
#ifdef SER
#include "comm_serial.hpp"
#else  // !SER
#include "comm_net_only.hpp"
#endif  // SER !SER
#else   // !ARDUINO
#include "comm_native.hpp"
#endif  // ARDUINO !ARDUINO

#include "out.hpp"
