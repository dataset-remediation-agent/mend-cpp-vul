#include "unity.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Disable main() from included file
#undef main
#define main disabled_main

// Include the CommandController file from src directory
#if TEST_FILE == 1
    #include "../../src/cwe78/CommandController01.c"
#elif TEST_FILE == 2
    #include "../../src/cwe78/CommandController02.c"
#elif TEST_FILE == 3
    #include "../../src/cwe78/CommandController03.c"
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
// CommandController01 Tests
// ============================================
#if TEST_FILE == 1
void test_exec_command_1_valid_command(void) {
    // Use "pwd" which is in the whitelist for remediated version
    // For non-remediated version, any command works
    const char* result = exec_command_1("pwd");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_command_1 should return NULL after executing command");
}

void test_exec_command_1_dangerous_command(void) {
    // Test that dangerous commands are executed (vulnerability in non-remediated)
    // In remediated version, this should return "Unauthorized command"
    const char* result = exec_command_1("echo 'dangerous'");
    // In non-remediated: returns NULL, in remediated: returns "Unauthorized command"
    if (result != NULL) {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block dangerous commands");
    } else {
        printf("    Dangerous command test: exec_command_1 executed dangerous command (non-remediated)\n");
    }
}

void test_exec_command_1_injection(void) {
    // Test command injection vulnerability
    // Use "pwd" which is allowed, but try injection
    const char* result = exec_command_1("pwd; echo 'injected'");
    // In non-remediated: returns NULL (injection works), in remediated: returns "Unauthorized command"
    if (result != NULL) {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block injection");
        printf("    Command injection test: exec_command_1 blocked injection (remediated)\n");
    } else {
        printf("    Command injection test: exec_command_1 is vulnerable to injection (non-remediated)\n");
    }
}

// ============================================
// CommandController02 Tests
// ============================================
#elif TEST_FILE == 2
void test_exec_command_2_null_input(void) {
    const char* result = exec_command_2(NULL);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "exec_command_2 should return error message for NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid command"), "Should return 'Invalid command' for NULL");
}

void test_exec_command_2_empty_string(void) {
    const char* result = exec_command_2("");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "exec_command_2 should return error message for empty string");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid command"), "Should return 'Invalid command' for empty string");
}

void test_exec_command_2_valid_command(void) {
    // Use "pwd" which is in the whitelist for remediated version
    const char* result = exec_command_2("pwd");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_command_2 should return NULL for valid commands");
}

void test_exec_command_2_injection(void) {
    // Test that validation doesn't prevent command injection
    // Use "pwd" which is allowed, but try injection
    const char* result = exec_command_2("pwd; echo 'injected'");
    // In non-remediated: returns NULL (injection works), in remediated: returns "Unauthorized command"
    if (result != NULL) {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block injection");
        printf("    Command injection test: exec_command_2 blocked injection (remediated)\n");
    } else {
        printf("    Command injection test: exec_command_2 is vulnerable to injection (non-remediated)\n");
    }
}

// ============================================
// CommandController03 Tests
// ============================================
#elif TEST_FILE == 3
void test_exec_command_3_valid_command(void) {
    // Use "pwd" which is in the whitelist for remediated version
    const char* result = exec_command_3("pwd");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_command_3 should return NULL for valid commands");
}

void test_exec_command_3_blocked_rm(void) {
    // CommandController03 blocks "rm" commands
    const char* result = exec_command_3("rm test.txt");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "exec_command_3 should return error message for 'rm'");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Command blocked"), "Should return 'Command blocked' for 'rm'");
}

void test_exec_command_3_injection_bypass(void) {
    // Try to bypass the rm check with command injection
    // In non-remediated: injection bypasses rm check, in remediated: whitelist blocks injection
    const char* result = exec_command_3("pwd; rm -f /tmp/test_file.txt");
    if (result != NULL) {
        // Remediated version should block this
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Unauthorized"), "Remediated version should block injection");
        printf("    Injection bypass test: exec_command_3 blocked injection (remediated)\n");
    } else {
        printf("    Injection bypass test: exec_command_3 can be bypassed with command injection (non-remediated)\n");
    }
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 1
        printf("=== CommandController01 Tests - exec_command_1 ===\n");
        RUN_TEST(test_exec_command_1_valid_command);
        RUN_TEST(test_exec_command_1_dangerous_command);
        RUN_TEST(test_exec_command_1_injection);
    #elif TEST_FILE == 2
        printf("=== CommandController02 Tests - exec_command_2 ===\n");
        RUN_TEST(test_exec_command_2_null_input);
        RUN_TEST(test_exec_command_2_empty_string);
        RUN_TEST(test_exec_command_2_valid_command);
        RUN_TEST(test_exec_command_2_injection);
    #elif TEST_FILE == 3
        printf("=== CommandController03 Tests - exec_command_3 ===\n");
        RUN_TEST(test_exec_command_3_valid_command);
        RUN_TEST(test_exec_command_3_blocked_rm);
        RUN_TEST(test_exec_command_3_injection_bypass);
    #endif
    
    return UNITY_END();
}
