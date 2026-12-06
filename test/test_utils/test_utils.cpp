#include <string>
#include <vector>

#include "../test.hpp"
#include "../test_capture.hpp"
#include "format.hpp"
#include "utils/utils.hpp"

#ifdef ARDUINO
#include "comms/comm.hpp"
#endif  // ARDUINO

auto setUp() -> void {}

auto tearDown() -> void {}

auto test_die() -> void {
    TEST_MESSAGE("Test base die");
    auto ret = bool{false};
    {
        auto exps = std::vector<std::string>{};
        exps.reserve(2);
        exps.emplace_back("Died: ");

        // NOLINTNEXTLINE(misc-const-correctness)
        OutputCapture capture;
        die("test_die"sv);
        ret = scan_lines(capture, exps, true);
    }
    TEST_ASSERT_EQUAL(true, ret);
}
auto test_base() -> void {
    UNITY_BEGIN();

    RUN_TEST(test_die);

    UNITY_END();
}

#ifdef ARDUINO
auto setup() -> void {
    static_cast<void>(Comm::get().init());
    delay(Delays::medium);
    test_base();
}

auto loop() -> void {
    delay(Delays::medium);
}
#else   // !ARDUINO
auto main() -> int {
    test_base();
    return 0;
}
#endif  // ARDUINO !ARDUINO
