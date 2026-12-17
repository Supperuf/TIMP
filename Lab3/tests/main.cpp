#include "test_support.h"
#include <iostream>
int main() {
#ifdef USE_UNITTESTPP
    return UnitTest::RunAllTests();
#else
    std::size_t passed = 0;
    for (const auto& test : local_test::list()) {
        try {
            test.run();
            ++passed;
            std::cout << "PASS " << test.name << '\n';
        } catch (const std::exception& e) {
            std::cout << "FAIL " << test.name << ": " << e.what() << '\n';
        } catch (...) {
            std::cout << "FAIL " << test.name << ": unknown exception\n";
        }
    }
    const auto total = local_test::list().size();
    std::cout << "Total: " << total << "; passed: " << passed
              << "; failed: " << total - passed << '\n';
    return passed == total ? 0 : 1;
#endif
}
