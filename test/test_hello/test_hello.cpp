#include <vector>

#include "../test.hpp"
#include "../test_capture.hpp"
#include "hello.hpp"
#include "static/constants.hpp"

#ifdef ARDUINO
#include "comms/comm.hpp"
#endif  // ARDUINO

auto setUp() -> void {}

auto tearDown() -> void {}

inline constexpr uint16_t setup_reserve = 5;

auto test_setup() -> void {
    TEST_MESSAGE("Test setup");
    auto ret = bool{false};
    {
        auto exps = std::vector<std::string>{};
        exps.reserve(setup_reserve);
        exps.emplace_back(Names::starting);
        exps.emplace_back(Names::git_version);
        exps.emplace_back(Names::firmware_version);
        exps.emplace_back(Names::build_time);
        exps.emplace_back(Names::started);

        // NOLINTNEXTLINE(misc-const-correctness)
        OutputCapture capture;
        hello_setup();
        ret = scan_lines(capture, exps);
    }
    TEST_ASSERT_EQUAL(true, ret);
}

inline constexpr uint16_t loop_reserve = 1;

auto test_loop() -> void {
    TEST_MESSAGE("Test loop");
    auto ret = bool{false};
    {
        auto exps = std::vector<std::string>{};
        exps.reserve(loop_reserve);
        exps.emplace_back(Names::looped);

        // NOLINTNEXTLINE(misc-const-correctness)
        OutputCapture capture;
        hello_loop();
        ret = scan_lines(capture, exps);
    }
    TEST_ASSERT_EQUAL(true, ret);
}

auto test_hello() -> void {
    UNITY_BEGIN();

    RUN_TEST(test_setup);
    RUN_TEST(test_loop);

    UNITY_END();
}

#ifdef ARDUINO
auto setup() -> void {
    static_cast<void>(Comm::get().init());
    delay(Delays::medium);
    test_hello();
}

auto loop() -> void {
    delay(Delays::medium);
}
#else   // !ARDUINO
auto main() -> int {
    test_hello();
    return 0;
}
#endif  // ARDUINO !ARDUINO
