#pragma once

// NOLINTBEGIN(bugprone-macro-parentheses)
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SINGLETON_CUSTOM_CTOR(ClassName)                   \
    friend class Singleton<ClassName>;                     \
                                                           \
public:                                                    \
    ClassName(const ClassName&) = delete;                  \
    auto operator=(const ClassName&)->ClassName& = delete; \
    ClassName(ClassName&&) = delete;                       \
    auto operator=(ClassName&&)->ClassName& = delete;      \
                                                           \
private:                                                   \
    ~ClassName() override = default;
// NOLINTEND(bugprone-macro-parentheses)

template <typename T>
class Singleton {
    protected:
        Singleton() = default;
        virtual ~Singleton() = default;

    public:
        Singleton(const Singleton&) = delete;
        auto operator=(const Singleton&) -> Singleton& = delete;
        Singleton(Singleton&&) = delete;
        auto operator=(Singleton&&) -> Singleton& = delete;

        static auto get() -> T& {
            // LCOV_EXCL_BR_START
            static T instance;
            // LCOV_EXCL_BR_STOP
            return instance;
        }
};
