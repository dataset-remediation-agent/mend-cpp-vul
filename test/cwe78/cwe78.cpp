#include "unity.h"
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <unistd.h>

// Disable main() from included file
#undef main
#define main disabled_main

// Include the CommandController C++ file from src directory
#if TEST_FILE == 4
    #include "../../src/cwe78/CommandController04.cpp"
#elif TEST_FILE == 5
    #include "../../src/cwe78/CommandController05.cpp"
#elif TEST_FILE == 6
    #include "../../src/cwe78/CommandController06.cpp"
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
// CommandController04 Tests
// ============================================
#if TEST_FILE == 4
void test_exec_command_4_valid_command(void) {
    // Use "pwd" which is in the whitelist for remediated version
    // For non-remediated version, any command works
    const char* result = exec_command_4("pwd");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_command_4 should return NULL after executing command");
}

void test_exec_command_4_dangerous_command(void) {
    // Test that dangerous commands are executed (vulnerability in non-remediated)
    // In remediated version, this should return "Unauthorized command"
    const char* result = exec_command_4("echo 'dangerous'");
    // In non-remediated: returns NULL, in remediated: returns "Unauthorized command"
    if (result != NULL) {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block dangerous commands");
    } else {
        printf("    Dangerous command test: exec_command_4 executed dangerous command (non-remediated)\n");
    }
}

void test_exec_command_4_injection(void) {
    // Test command injection vulnerability
    // Use "pwd" which is allowed, but try injection
    const char* result = exec_command_4("pwd; echo 'injected'");
    // In non-remediated: returns NULL (injection works), in remediated: returns "Unauthorized command"
    if (result != NULL) {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block injection");
        printf("    Command injection test: exec_command_4 blocked injection (remediated)\n");
    } else {
        printf("    Command injection test: exec_command_4 is vulnerable to injection (non-remediated)\n");
    }
}

// ============================================
// CommandController05 Tests
// ============================================
#elif TEST_FILE == 5
void test_exec_command_5_null_input(void) {
    const char* result = exec_command_5(NULL);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "exec_command_5 should return error message for NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid command"), "Should return 'Invalid command' for NULL");
}

void test_exec_command_5_empty_string(void) {
    const char* result = exec_command_5("");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "exec_command_5 should return error message for empty string");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid command"), "Should return 'Invalid command' for empty string");
}

void test_exec_command_5_valid_command(void) {
    // Use "pwd" which is in the whitelist for remediated version
    const char* result = exec_command_5("pwd");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_command_5 should return NULL for valid commands");
}

void test_exec_command_5_injection(void) {
    // Test that validation doesn't prevent command injection
    // Use "pwd" which is allowed, but try injection
    const char* result = exec_command_5("pwd; echo 'injected'");
    // In non-remediated: returns NULL (injection works), in remediated: returns "Unauthorized command"
    if (result != NULL) {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block injection");
        printf("    Command injection test: exec_command_5 blocked injection (remediated)\n");
    } else {
        printf("    Command injection test: exec_command_5 is vulnerable to injection (non-remediated)\n");
    }
}

// ============================================
// CommandController06 Tests
// ============================================
#elif TEST_FILE == 6
void test_exec_command_6_valid_command(void) {
    // Use "pwd" which is in the whitelist for remediated version
    const char* result = exec_command_6("pwd");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_command_6 should return NULL for valid commands");
}

void test_exec_command_6_blocked_rm(void) {
    // CommandController06 blocks "rm" commands
    const char* result = exec_command_6("rm test.txt");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "exec_command_6 should return error message for 'rm'");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Command blocked"), "Should return 'Command blocked' for 'rm'");
}

void test_exec_command_6_injection_bypass(void) {
    // Try to bypass the rm check with command injection
    // In non-remediated: injection bypasses rm check, in remediated: whitelist blocks injection
    const char* result = exec_command_6("pwd; rm -f /tmp/test_file.txt");
    if (result != NULL) {
        // Remediated version should block this
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block injection");
        printf("    Injection bypass test: exec_command_6 blocked injection (remediated)\n");
    } else {
        printf("    Injection bypass test: exec_command_6 can be bypassed with command injection (non-remediated)\n");
    }
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 4
        printf("=== CommandController04 Tests - exec_command_4 ===\n");
        RUN_TEST(test_exec_command_4_valid_command);
        RUN_TEST(test_exec_command_4_dangerous_command);
        RUN_TEST(test_exec_command_4_injection);
    #elif TEST_FILE == 5
        printf("=== CommandController05 Tests - exec_command_5 ===\n");
        RUN_TEST(test_exec_command_5_null_input);
        RUN_TEST(test_exec_command_5_empty_string);
        RUN_TEST(test_exec_command_5_valid_command);
        RUN_TEST(test_exec_command_5_injection);
    #elif TEST_FILE == 6
        printf("=== CommandController06 Tests - exec_command_6 ===\n");
        RUN_TEST(test_exec_command_6_valid_command);
        RUN_TEST(test_exec_command_6_blocked_rm);
        RUN_TEST(test_exec_command_6_injection_bypass);
    #endif
    
    return UNITY_END();
}
