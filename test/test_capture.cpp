#include "test_capture.hpp"

#include "comms/comm.hpp"

auto OutputCapture::restore() -> void {
    if (!restored_) {
        Comm::get().set_test_output(nullptr);
        restored_ = true;
    }
}

#ifdef ARDUINO
// NOLINTNEXTLINE(hicpp-use-equals-default,modernize-use-equals-default)
OutputCapture::OutputCapture() {
    Comm::get().set_test_output(this);
}
#else  // !ARDUINO
// NOLINTNEXTLINE(hicpp-use-equals-default,modernize-use-equals-default)
OutputCapture::OutputCapture() {
    Comm::get().set_test_output(&buffer_);
}

#endif  // ARDUINO !ARDUINO

auto scan_line(OutputCapture& capture, const std::string& exp, bool debug)
    -> bool {
    auto full = capture.str();
    auto ret = bool{true};
    if (debug) {
        TEST_MESSAGE("Scan Line");
        TEST_MESSAGE(full.c_str());
        TEST_MESSAGE("For:");
        TEST_MESSAGE(exp.c_str());
    }
    auto ift = full.find(exp);
    if (ift == std::string::npos) {
        ret = false;
    }
    return ret;
}

auto scan_lines(OutputCapture& capture, const std::vector<std::string>& exps,
                bool debug) -> bool {
    const auto full = capture.str();
    auto ret = bool{true};
    if (debug) {
        TEST_MESSAGE("Scan Lines");
        TEST_MESSAGE(full.c_str());
        TEST_MESSAGE("For:");
        for (const auto& exp : exps) {
            TEST_MESSAGE(exp.c_str());
        }
    }
    for (const auto& exp : exps) {
        // TEST_MESSAGE(exp.c_str());
        auto it = full.find(exp);
        if (it == std::string::npos) {
            // TEST_MESSAGE(exp.c_str());
            ret = false;
            break;
        }
    }
    return ret;
}
