#include <string>

#include "../test.hpp"
#include "../test_capture.hpp"
#include "comms/comm.hpp"

constexpr auto test_line = "System ready"sv;
constexpr auto test_s = "This is a test"s;
constexpr auto test_s2 = "Net send"s;

auto setUp() -> void {}

auto tearDown() -> void {}

auto test_debug() -> void {
    TEST_MESSAGE("test output debug");
    auto ret = bool{false};
    {
        // NOLINTNEXTLINE(misc-const-correctness)
        OutputCapture capture;

        auto expected =
            std::string("&[This is a test] @test/test_comms/test_comms.cpp:");
        DEBUG(test_s);
        ret = scan_line(capture, expected, true);
    }
    TEST_ASSERT_EQUAL(true, ret);
}

auto test_ni() -> void {
    TEST_MESSAGE("test output debug ni");
    auto ret = bool{false};
    {
        // NOLINTNEXTLINE(misc-const-correctness)
        OutputCapture capture;

        auto expected = std::string(
            "&Not Implemented: [This is a test] "
            "@test/test_comms/test_comms.cpp:");
        NI(test_s);
        ret = scan_line(capture, expected);
    }
    TEST_ASSERT_EQUAL(true, ret);
}

auto test_emit_local() -> void {
    TEST_MESSAGE("test output emit");
    auto ret = bool{false};

    // NOLINTNEXTLINE(misc-const-correctness)
    OutputCapture capture;
    emit_local(test_s);
    ret = scan_line(capture, test_s);
    TEST_ASSERT_EQUAL(true, ret);
}

auto test_emit() -> void {
    TEST_MESSAGE("test output emit");
    auto ret = bool{false};

    // NOLINTNEXTLINE(misc-const-correctness)
    OutputCapture capture;
    ret = emit(test_s);
    TEST_ASSERT_EQUAL(true, ret);
    ret = scan_line(capture, test_s);
    TEST_ASSERT_EQUAL(true, ret);
}

auto test_comms() -> void {
    UNITY_BEGIN();

    RUN_TEST(test_debug);
    RUN_TEST(test_ni);
    RUN_TEST(test_emit_local);
    RUN_TEST(test_emit);

    UNITY_END();
}

#ifdef ARDUINO
auto setup() -> void {
    static_cast<void>(Comm::get().init());
    delay(Delays::medium);
    test_comms();
}

auto loop() -> void {
    delay(Delays::medium);
}
#else   // !ARDUINO
auto main() -> int {
    test_comms();
    return 0;
}
#endif  // ARDUINO !ARDUINO
