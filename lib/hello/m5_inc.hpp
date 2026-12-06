#pragma once

#ifdef IS_M5
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#pragma GCC diagnostic ignored "-Woverloaded-virtual"
// #pragma GCC diagnostic ignored "-Werror=overloaded-virtual="
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#include <M5Unified.h>
#pragma GCC diagnostic pop
#endif  // IS_M5
