#pragma once

#include <string_view>

#include "format.hpp"
#include "top.hpp"

using namespace std::string_view_literals;

// NOLINTNEXTLINE(modernize-macro-to-enum)
#define DEBUG_SYM '&'
#define DEBUG_SYM_S "&"

#ifdef ARDUINO
#ifdef SER
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define DEBUG(X) debug(X, __FILE__, __LINE__)
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define NI(X) debug(X, __FILE__, __LINE__, true)
#else  // ! SER
#define DEBUG(X)
#define NI(X)
#endif  // SER !SER
#else   // ! ARDUINO
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define DEBUG(X) debug(X, __FILE__, __LINE__)
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define NI(X) debug(X, __FILE__, __LINE__, true)
#endif  // ARDUINO !ARDUINO

// convenience access function
[[nodiscard]] auto emit(std::string_view msg, bool broadcast = false) -> bool;
auto emit_local(std::string_view msg) -> void;

template <typename T>
void debug(T var, const char* fname, int line, bool notimp = false) {
    auto nim = ""sv;
    if (notimp) {
        nim = "Not Implemented: "sv;
    }
    static_cast<void>(emit(
        format(DEBUG_SYM_S "{}[{}] @{}:{}", nim, var, fname, line), false));
}
