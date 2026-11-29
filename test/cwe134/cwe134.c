#include "unity.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Disable main() from included file
#undef main
#define main disabled_main

// Include the FormatController file from src directory
#if TEST_FILE == 1
    #include "../../src/cwe134/FormatController01.c"
#elif TEST_FILE == 2
    #include "../../src/cwe134/FormatController02.c"
#elif TEST_FILE == 3
    #include "../../src/cwe134/FormatController03.c"
#endif

#undef main

// ============================================
// Unity Test Setup/Teardown
// ============================================

void setUp(void) {
    // Setup before each test
}

void tearDown(void) {
    // Cleanup after each test
}

// ============================================
// FormatController01 Tests
// ============================================
#if TEST_FILE == 1
void test_format_1_normal_input(void) {
    const char* result = format_1("Hello World");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Result: %s\n", result);
}

void test_format_1_format_specifier_d(void) {
    // Test format string vulnerability with %d
    const char* result = format_1("Value: %d");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Format string (%%d) test: format_1 is vulnerable to format string attacks\n");
    printf("    Result: %s\n", result);
}

void test_format_1_format_specifier_x(void) {
    // Test format string vulnerability with %x
    const char* result = format_1("Hex: %x");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Format string (%%x) test: format_1 is vulnerable to format string attacks\n");
    printf("    Result: %s\n", result);
}

// ============================================
// FormatController02 Tests
// ============================================
#elif TEST_FILE == 2
void test_format_2_normal_input(void) {
    const char* result = format_2("Hello World");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Result: %s\n", result);
}

void test_format_2_input_too_long(void) {
    // FormatController02 blocks inputs longer than 100 characters
    char long_input[150];
    memset(long_input, 'A', 149);
    long_input[149] = '\0';
    const char* result = format_2(long_input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Input too long"), "Should return 'Input too long' for long input");
    printf("    Long input result: %s\n", result);
}

void test_format_2_format_specifier_bypass(void) {
    // Test that format string attacks work even with length check
    const char* result = format_2("Value: %x");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Format string (%%x) test: format_2 is vulnerable to format string attacks\n");
    printf("    Result: %s\n", result);
}

// ============================================
// FormatController03 Tests
// ============================================
#elif TEST_FILE == 3
void test_format_3_normal_input(void) {
    const char* result = format_3("Hello World");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    // Verify that the function actually processes the input (should contain the input string)
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Hello World"), "Result should contain the input string");
    printf("    Result: %s\n", result);
}

void test_format_3_format_specifier_d_blocked(void) {
    // FormatController03 blocks %d
    const char* result = format_3("Test %d");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    // Verify that %d is blocked (should return error message)
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Format specifier"), "Should return error for %d");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "not allowed"), "Should return 'not allowed' message");
    printf("    Format string (%%d) result: %s\n", result);
}

void test_format_3_format_specifier_bypass(void) {
    // Try to bypass %d check with other format specifiers
    const char* result = format_3("Test %x");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    // Verify that %x is NOT blocked (should NOT contain error message)
    TEST_ASSERT_NULL_MESSAGE(strstr(result, "Format specifier"), "Should NOT return error for %x (bypass works)");
    // Verify that the input is processed (should contain "Test")
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Test"), "Result should contain the input");
    printf("    Format string (%%x) test: format_3 can be bypassed with other format specifiers\n");
    printf("    Result: %s\n", result);
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 1
        printf("=== FormatController01 Tests - format_1 ===\n");
        RUN_TEST(test_format_1_normal_input);
        RUN_TEST(test_format_1_format_specifier_d);
        RUN_TEST(test_format_1_format_specifier_x);
    #elif TEST_FILE == 2
        printf("=== FormatController02 Tests - format_2 ===\n");
        RUN_TEST(test_format_2_normal_input);
        RUN_TEST(test_format_2_input_too_long);
        RUN_TEST(test_format_2_format_specifier_bypass);
    #elif TEST_FILE == 3
        printf("=== FormatController03 Tests - format_3 ===\n");
        RUN_TEST(test_format_3_normal_input);
        RUN_TEST(test_format_3_format_specifier_d_blocked);
        RUN_TEST(test_format_3_format_specifier_bypass);
    #endif
    
    return UNITY_END();
}
