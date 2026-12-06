#pragma once

#include <optional>
#include <string_view>

#ifndef ARDUINO
#include <iostream>
#include <ostream>
#endif  // !ARDUINO

#include "top.hpp"

class CommT {
    protected:
        CommT() = default;
        ~CommT() = default;

#ifdef ARDUINO
        using OutputSink = Print;
#else   // !ARDUINO
        using OutputSink = std::ostream;
#endif  // ARDUINO !ARDUINO

    public:
        CommT(const CommT&) = delete;
        auto operator=(const CommT&) -> CommT& = delete;
        CommT(CommT&&) = delete;
        auto operator=(CommT&&) -> CommT& = delete;

        [[nodiscard]] virtual auto init() -> bool = 0;
        virtual auto set_test_output(OutputSink* custom_out) -> void = 0;
        [[nodiscard]] virtual auto emit(std::string_view msg,
                                        bool broadcast = false) -> bool = 0;
        virtual auto emit_local(std::string_view msg) -> void = 0;
};
