#include <type_traits>

#include "../test.hpp"
#include "templates/singleton.hpp"

class Test : public Singleton<Test> {
        SINGLETON_CUSTOM_CTOR(Test)

    private:
        Test() = default;

        uint8_t val_ = uint8_t{0};

    public:
        auto set_val(const uint8_t val) -> void {
            val_ = val;
        }
        auto get_val() const -> uint8_t {
            return val_;
        }
};

constexpr uint8_t new_val = 32;

auto setUp() -> void {}

auto tearDown() -> void {}

auto test_singleton_use() -> void {
    TEST_ASSERT_EQUAL(0, Test::get().get_val());
    Test::get().set_val(new_val);
    TEST_ASSERT_EQUAL(new_val, Test::get().get_val());
    Test::get().set_val(0);
    TEST_ASSERT_EQUAL(0, Test::get().get_val());
}

void test_singleton_same() {
    Test& test1 = Test::get();
    Test& test2 = Test::get();

    TEST_ASSERT_EQUAL(&test1, &test2);
    TEST_ASSERT_EQUAL(0, test1.get_val());
    TEST_ASSERT_EQUAL(test1.get_val(), test2.get_val());
    test1.set_val(new_val);
    TEST_ASSERT_EQUAL(new_val, test1.get_val());
    TEST_ASSERT_EQUAL(test1.get_val(), test2.get_val());
    test1.set_val(0);
    TEST_ASSERT_EQUAL(0, test2.get_val());
    TEST_ASSERT_EQUAL(test1.get_val(), test2.get_val());
}

auto test_singleton() -> void {
    UNITY_BEGIN();
    RUN_TEST(test_singleton_traits<Test>);
    RUN_TEST(test_singleton_use);
    RUN_TEST(test_singleton_same);

    UNITY_END();
}

#ifdef ARDUINO
auto setup() -> void {
    delay(Delays::medium);
    test_singleton();
}

auto loop() -> void {
    delay(Delays::medium);
}
#else   // !ARDUINO
auto main() -> int {
    test_singleton();
    return 0;
}
#endif  // ARDUINO !ARDUINO
