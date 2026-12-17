#pragma once
#include <stdexcept>
#ifdef USE_UNITTESTPP
#include <UnitTest++/UnitTest++.h>
#define CASE(name) TEST(name)
#define EQUAL(expected, actual) CHECK((expected) == (actual))
#define THROWS(expression, type) CHECK_THROW(static_cast<void>(expression), type)
#else
#include <vector>
#include <iostream>
namespace local_test {
    using Function = void(*)();
    struct Test { const char* name; Function run; };
    inline std::vector<Test>& list() {
        static std::vector<Test> tests;
        return tests;
    }
    struct Register {
        Register(const char* name, Function fn) {
            list().push_back({name, fn});
        }
    };
}
#define CASE(name) void name(); \
    static local_test::Register reg_##name(#name, name); void name()
#define EQUAL(expected, actual) do { \
    if (!((expected) == (actual))) throw std::runtime_error("Mismatch"); \
} while (false)
#define THROWS(expression, type) do { \
    bool caught = false; \
    try { static_cast<void>(expression); } catch (const type&) { caught = true; } \
    if (!caught) throw std::runtime_error("Expected exception: " #type); \
} while (false)
#endif
