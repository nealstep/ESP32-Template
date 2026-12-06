#pragma once

#ifdef ARDUINO
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include <Arduino.h>
#pragma GCC diagnostic pop
#else  // !ARDUINO
#include <cstdint>
#endif  // ARDUINO !ARDUINO
