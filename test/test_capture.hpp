#pragma once

#include <string>
#include <vector>

#include "test.hpp"

#ifdef ARDUINO
class OutputCapture : public Print {
    private:
        auto restore() -> void;
        std::string buffer_{};
        bool restored_{false};

    public:
        OutputCapture();
        ~OutputCapture() override {
            restore();
        }

        OutputCapture(const OutputCapture&) = delete;
        auto operator=(const OutputCapture&) -> OutputCapture& = delete;
        OutputCapture(OutputCapture&&) = delete;
        auto operator=(OutputCapture&&) -> OutputCapture& = delete;

        auto write(uint8_t wbyte) -> size_t override {
            buffer_.push_back(static_cast<char>(wbyte));
            return 1;
        }

        auto write(const uint8_t* buffer, size_t size) -> size_t override {
            buffer_.append(reinterpret_cast<const char*>(buffer), size);
            return size;
        }

        auto str() -> std::string {
            restore();
            return buffer_;
        }
};
#else
#include <sstream>

class OutputCapture {
    private:
        auto restore() -> void;
        std::ostringstream buffer_ = std::ostringstream{};
        bool restored_{false};

    public:
        OutputCapture();
        ~OutputCapture() {
            restore();
        }

        OutputCapture(const OutputCapture&) = delete;
        auto operator=(const OutputCapture&) -> OutputCapture& = delete;
        OutputCapture(OutputCapture&&) = delete;
        auto operator=(OutputCapture&&) -> OutputCapture& = delete;

        auto str() -> std::string {
            restore();
            return buffer_.str();
        }
};
#endif

auto scan_line(OutputCapture& capture, const std::string& exp,
               bool debug = false) -> bool;
auto scan_lines(OutputCapture& capture, const std::vector<std::string>& exps,
                bool debug = false) -> bool;