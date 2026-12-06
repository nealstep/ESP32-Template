#include "comm_native.hpp"

#ifndef ARDUINO

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
auto Comm::emit(std::string_view msg, bool /* broadcast */) -> bool {
    emit_local(msg);
    return true;
}

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
auto Comm::emit_local(std::string_view msg) -> void {
    if (g_output_ != nullptr) {
        (*g_output_) << msg << std::endl;
    }
}
#endif  // !ARDUINO
