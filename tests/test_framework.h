#ifndef TESTS_TEST_FRAMEWORK_H
#define TESTS_TEST_FRAMEWORK_H

#include <iostream>

namespace testing {

inline int& failureCount() {
    static int count = 0;
    return count;
}

}

#define CHECK(condition)                                                                       \
    do {                                                                                       \
        if (!(condition)) {                                                                    \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << ": " << #condition << '\n'; \
            ++testing::failureCount();                                                         \
        }                                                                                      \
    } while (false)

#define CHECK_EQ(actual, expected)                                                             \
    do {                                                                                       \
        const auto actualValue = (actual);                                                     \
        const auto expectedValue = (expected);                                                 \
        if (!(actualValue == expectedValue)) {                                                 \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << ": " << #actual             \
                      << " == " << #expected << " (" << actualValue << " vs " << expectedValue \
                      << ")\n";                                                                 \
            ++testing::failureCount();                                                         \
        }                                                                                      \
    } while (false)

#define REPORT_RESULTS()                                                                       \
    do {                                                                                       \
        if (testing::failureCount() == 0) {                                                    \
            std::cout << "OK\n";                                                               \
            return 0;                                                                          \
        }                                                                                      \
        std::cerr << testing::failureCount() << " check(s) failed\n";                          \
        return 1;                                                                              \
    } while (false)

#endif
