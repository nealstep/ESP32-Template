#pragma once

#ifndef ARDUINO

#include "templates/commt.hpp"
#include "templates/singleton.hpp"

// NOLINTNEXTLINE(cppcoreguidelines-virtual-class-destructor)
class Comm final : public CommT, public Singleton<Comm> {
        SINGLETON_CUSTOM_CTOR(Comm)

    private:
        Comm() = default;

    public:
        using OutputSink = std::ostream;

    private:
        OutputSink* g_output_{&std::cout};

    public:
        [[nodiscard]] auto init() -> bool override {
            return true;
        }

        [[nodiscard]] auto emit(std::string_view msg, bool broadcast = false)
            -> bool override;

        auto emit_local(std::string_view msg) -> void override;

        // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
        auto set_test_output(OutputSink* custom_out) -> void override {
            if (custom_out != nullptr) {
                g_output_ = custom_out;
                return;
            }
            g_output_ = &std::cout;
        }
};

#endif  // !ARDUINO
