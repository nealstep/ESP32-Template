#include "comm.hpp"

// convenience function
auto emit(std::string_view msg, bool broadcast) -> bool {
    return Comm::get().emit(msg, broadcast);
}

auto emit_local(std::string_view msg) -> void {
    Comm::get().emit_local(msg);
}
