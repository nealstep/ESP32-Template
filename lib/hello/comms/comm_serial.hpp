#pragma once

#ifdef ARDUINO
#include "templates/commt.hpp"
#include "templates/singleton.hpp"

// NOLINTNEXTLINE(cppcoreguidelines-virtual-class-destructor)
class Comm final : public CommT, public Singleton<Comm> {
        SINGLETON_CUSTOM_CTOR(Comm)

    public:
        using OutputSink = Print;

    private:
        Comm() = default;

        bool use_serial_{false};
        bool serial_ready_{false};
        uint32_t serial_speed_{0};

        OutputSink* g_output_ = &Serial;

    public:
        [[nodiscard]] auto init() -> bool override;
        [[nodiscard]] auto emit(std::string_view msg, bool broadcast = false)
            -> bool override;
        auto emit_local(std::string_view msg) -> void override;
        // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
        auto set_test_output(OutputSink* custom_out) -> void override {
            if (custom_out != nullptr) {
                g_output_ = custom_out;
                return;
            }
            g_output_ = &Serial;
        }
};

#endif  // ARDUINO
