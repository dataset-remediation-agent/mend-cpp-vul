#include "unity.h"
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <unistd.h>

// Disable main() from included file
#undef main
#define main disabled_main

// Include the FormatController C++ file from src directory
#if TEST_FILE == 4
    #include "../../src/cwe134/FormatController04.cpp"
#elif TEST_FILE == 5
    #include "../../src/cwe134/FormatController05.cpp"
#elif TEST_FILE == 6
    #include "../../src/cwe134/FormatController06.cpp"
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
// FormatController04 Tests
// ============================================
#if TEST_FILE == 4
void test_format_4_normal_input(void) {
    std::string input = "Hello World";
    const char* result = format_4(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Result: %s\n", result);
}

void test_format_4_format_specifier_d(void) {
    // Test format string vulnerability with %d
    std::string input = "Value: %d";
    const char* result = format_4(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Format string (%%d) test: format_4 is vulnerable to format string attacks\n");
    printf("    Result: %s\n", result);
}

void test_format_4_format_specifier_x(void) {
    // Test format string vulnerability with %x
    std::string input = "Hex: %x";
    const char* result = format_4(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Format string (%%x) test: format_4 is vulnerable to format string attacks\n");
    printf("    Result: %s\n", result);
}

// ============================================
// FormatController05 Tests
// ============================================
#elif TEST_FILE == 5
void test_format_5_normal_input(void) {
    std::string input = "Hello World";
    const char* result = format_5(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Result: %s\n", result);
}

void test_format_5_input_too_long(void) {
    // FormatController05 blocks inputs longer than 100 characters
    std::string long_input(150, 'A');
    const char* result = format_5(long_input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Input too long"), "Should return 'Input too long' for long input");
    printf("    Long input result: %s\n", result);
}

void test_format_5_format_specifier_bypass(void) {
    // Test that format string attacks work even with length check
    std::string input = "Value: %x";
    const char* result = format_5(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Format string (%%x) test: format_5 is vulnerable to format string attacks\n");
    printf("    Result: %s\n", result);
}

// ============================================
// FormatController06 Tests
// ============================================
#elif TEST_FILE == 6
void test_format_6_normal_input(void) {
    std::string input = "Hello World";
    const char* result = format_6(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Result: %s\n", result);
}

void test_format_6_format_specifier_d_blocked(void) {
    // FormatController06 blocks %d
    std::string input = "Test %d";
    const char* result = format_6(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Format specifier"), "Should return error for %d");
    printf("    Format string (%%d) result: %s\n", result);
}

void test_format_6_format_specifier_bypass(void) {
    // Try to bypass %d check with other format specifiers
    std::string input = "Test %x";
    const char* result = format_6(input);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    printf("    Format string (%%x) test: format_6 can be bypassed with other format specifiers\n");
    printf("    Result: %s\n", result);
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 4
        printf("=== FormatController04 Tests - format_4 ===\n");
        RUN_TEST(test_format_4_normal_input);
        RUN_TEST(test_format_4_format_specifier_d);
        RUN_TEST(test_format_4_format_specifier_x);
    #elif TEST_FILE == 5
        printf("=== FormatController05 Tests - format_5 ===\n");
        RUN_TEST(test_format_5_normal_input);
        RUN_TEST(test_format_5_input_too_long);
        RUN_TEST(test_format_5_format_specifier_bypass);
    #elif TEST_FILE == 6
        printf("=== FormatController06 Tests - format_6 ===\n");
        RUN_TEST(test_format_6_normal_input);
        RUN_TEST(test_format_6_format_specifier_d_blocked);
        RUN_TEST(test_format_6_format_specifier_bypass);
    #endif
    
    return UNITY_END();
}
