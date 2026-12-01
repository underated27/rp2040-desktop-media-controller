/**
 * @file test_framework.h
 * @brief Lightweight Host-Side Assertion and Test Suite Framework
 */

#ifndef TEST_FRAMEWORK_H_
#define TEST_FRAMEWORK_H_

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

extern int g_tests_run;
extern int g_tests_passed;
extern int g_tests_failed;

#define TEST_SUITE_START(suite_name) \
    printf("\n=== Running Test Suite: %s ===\n", suite_name)

#define RUN_TEST(test_func) do { \
    g_tests_run++; \
    printf("  [RUN]  %-40s ... ", #test_func); \
    bool _test_res = test_func(); \
    if (_test_res) { \
        g_tests_passed++; \
        printf("PASSED\n"); \
    } else { \
        g_tests_failed++; \
        printf("FAILED\n"); \
    } \
} while(0)

#define ASSERT_TRUE(condition) do { \
    if (!(condition)) { \
        printf("\n    FAIL: %s (at %s:%d)\n", #condition, __FILE__, __LINE__); \
        return false; \
    } \
} while(0)

#define ASSERT_FALSE(condition) do { \
    if (condition) { \
        printf("\n    FAIL: NOT %s (at %s:%d)\n", #condition, __FILE__, __LINE__); \
        return false; \
    } \
} while(0)

#define ASSERT_EQ(actual, expected) do { \
    if ((actual) != (expected)) { \
        printf("\n    FAIL: Expected %lld, got %lld (at %s:%d)\n", \
               (long long)(expected), (long long)(actual), __FILE__, __LINE__); \
        return false; \
    } \
} while(0)

#define ASSERT_STR_EQ(actual, expected) do { \
    if (strcmp((actual), (expected)) != 0) { \
        printf("\n    FAIL: Expected \"%s\", got \"%s\" (at %s:%d)\n", \
               (expected), (actual), __FILE__, __LINE__); \
        return false; \
    } \
} while(0)

#endif /* TEST_FRAMEWORK_H_ */
