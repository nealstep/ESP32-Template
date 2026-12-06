#include "comm_serial.hpp"

#ifdef ARDUINO
#include "static/constants.hpp"

auto Comm::init() -> bool {
    use_serial_ = true;
    SER.begin(SERIAL_SPEED);
    delay(Delays::startup);
    serial_ready_ = true;
    return true;
}

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
auto Comm::emit(std::string_view msg, bool /* broadcast */) -> bool {
    emit_local(msg);
    return true;
}

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
auto Comm::emit_local(std::string_view msg) -> void {
    if (g_output_ != nullptr) {
        g_output_->write(msg.data(), msg.size());
        g_output_->println();
    }
}
#endif  // ARDUINO
