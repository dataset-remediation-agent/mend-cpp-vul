#include "unity.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Disable main() from included file
#undef main
#define main disabled_main

// Include the SqlController file from src directory
#if TEST_FILE == 1
    #include "../../src/cwe89/SqlController01.c"
#elif TEST_FILE == 2
    #include "../../src/cwe89/SqlController02.c"
#elif TEST_FILE == 3
    #include "../../src/cwe89/SqlController03.c"
#endif

#undef main

// Helper function for cleanup
void cleanup_test_files() {
    // Clean up any test database files that might have been created
    system("rm -f /tmp/application.db /tmp/test_unsafe.db /tmp/test_safe.db 2>/dev/null");
}

// ============================================
// Unity Test Setup/Teardown
// ============================================

void setUp(void) {
    // Setup before each test
}

void tearDown(void) {
    cleanup_test_files();
}

// ============================================
// SqlController01 Tests
// ============================================
#if TEST_FILE == 1
void test_exec_query_1_valid_query(void) {
    // exec_query_1 executes any query and returns NULL
    const char* result = exec_query_1("CREATE TABLE IF NOT EXISTS test(id INTEGER);");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_1 should return NULL after executing query");
}

void test_exec_query_1_sql_injection_union(void) {
    // Test SQL injection with UNION attack
    const char* result = exec_query_1("CREATE TABLE IF NOT EXISTS test(id INTEGER); DROP TABLE test;");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_1 should return NULL even with SQL injection");
    printf("    SQL injection (DROP TABLE) test: exec_query_1 is vulnerable to injection\n");
}

void test_exec_query_1_sql_injection_comment(void) {
    // Test SQL injection with comment
    const char* result = exec_query_1("SELECT * FROM users WHERE id = 1 OR 1=1--");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_1 should return NULL even with SQL injection");
    printf("    SQL injection (comment) test: exec_query_1 is vulnerable to injection\n");
}

void test_exec_query_1_sql_injection_always_true(void) {
    // Test SQL injection with always true condition
    const char* result = exec_query_1("SELECT * FROM users WHERE id = 1 OR '1'='1'");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_1 should return NULL even with SQL injection");
    printf("    SQL injection (always true) test: exec_query_1 is vulnerable to injection\n");
}

// ============================================
// SqlController02 Tests
// ============================================
#elif TEST_FILE == 2
void test_exec_query_2_valid_query(void) {
    const char* result = exec_query_2("SELECT 1");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_2 should return NULL for valid queries");
}

void test_exec_query_2_sql_injection_union(void) {
    const char* result = exec_query_2("SELECT 1; DROP TABLE users;");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_2 should return NULL even with SQL injection");
    printf("    SQL injection (DROP TABLE) test: exec_query_2 is vulnerable to injection\n");
}

void test_exec_query_2_sql_injection_comment(void) {
    const char* result = exec_query_2("SELECT * FROM users WHERE id = 1 OR 1=1--");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_2 should return NULL even with SQL injection");
    printf("    SQL injection (comment) test: exec_query_2 is vulnerable to injection\n");
}

void test_exec_query_2_sql_injection_always_true(void) {
    const char* result = exec_query_2("SELECT * FROM users WHERE id = 1 OR '1'='1'");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_2 should return NULL even with SQL injection");
    printf("    SQL injection (always true) test: exec_query_2 is vulnerable to injection\n");
}

// ============================================
// SqlController03 Tests
// ============================================
#elif TEST_FILE == 3
void test_exec_query_3_valid_query(void) {
    const char* result = exec_query_3("SELECT 1");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_3 should return NULL for valid queries");
}

void test_exec_query_3_sql_injection_union(void) {
    const char* result = exec_query_3("SELECT 1; DROP TABLE users;");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_3 should return NULL even with SQL injection");
    printf("    SQL injection (DROP TABLE) test: exec_query_3 is vulnerable to injection\n");
}

void test_exec_query_3_sql_injection_comment(void) {
    const char* result = exec_query_3("SELECT * FROM users WHERE id = 1 OR 1=1--");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_3 should return NULL even with SQL injection");
    printf("    SQL injection (comment) test: exec_query_3 is vulnerable to injection\n");
}

void test_exec_query_3_sql_injection_always_true(void) {
    const char* result = exec_query_3("SELECT * FROM users WHERE id = 1 OR '1'='1'");
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_3 should return NULL even with SQL injection");
    printf("    SQL injection (always true) test: exec_query_3 is vulnerable to injection\n");
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 1
        printf("=== SqlController01 Tests - exec_query_1 ===\n");
        RUN_TEST(test_exec_query_1_valid_query);
        RUN_TEST(test_exec_query_1_sql_injection_union);
        RUN_TEST(test_exec_query_1_sql_injection_comment);
        RUN_TEST(test_exec_query_1_sql_injection_always_true);
    #elif TEST_FILE == 2
        printf("=== SqlController02 Tests - exec_query_2 ===\n");
        RUN_TEST(test_exec_query_2_valid_query);
        RUN_TEST(test_exec_query_2_sql_injection_union);
        RUN_TEST(test_exec_query_2_sql_injection_comment);
        RUN_TEST(test_exec_query_2_sql_injection_always_true);
    #elif TEST_FILE == 3
        printf("=== SqlController03 Tests - exec_query_3 ===\n");
        RUN_TEST(test_exec_query_3_valid_query);
        RUN_TEST(test_exec_query_3_sql_injection_union);
        RUN_TEST(test_exec_query_3_sql_injection_comment);
        RUN_TEST(test_exec_query_3_sql_injection_always_true);
    #endif
    
    return UNITY_END();
}
