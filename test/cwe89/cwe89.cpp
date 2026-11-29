#include "unity.h"
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <unistd.h>

// Disable main() from included file
#undef main
#define main disabled_main

// Include the SqlController C++ file from src directory
#if TEST_FILE == 4
    #include "../../src/cwe89/SqlController04.cpp"
#elif TEST_FILE == 5
    #include "../../src/cwe89/SqlController05.cpp"
#elif TEST_FILE == 6
    #include "../../src/cwe89/SqlController06.cpp"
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
// SqlController04 Tests
// ============================================
#if TEST_FILE == 4
void test_exec_query_4_valid_query(void) {
    // exec_query_4 executes any query and returns NULL
    std::string query = "CREATE TABLE IF NOT EXISTS test(id INTEGER);";
    const char* result = exec_query_4(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_4 should return NULL after executing query");
}

void test_exec_query_4_sql_injection_union(void) {
    // Test SQL injection with UNION attack
    std::string query = "CREATE TABLE IF NOT EXISTS test(id INTEGER); DROP TABLE test;";
    const char* result = exec_query_4(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_4 should return NULL even with SQL injection");
    printf("    SQL injection (DROP TABLE) test: exec_query_4 is vulnerable to injection\n");
}

void test_exec_query_4_sql_injection_comment(void) {
    // Test SQL injection with comment
    std::string query = "SELECT * FROM users WHERE id = 1 OR 1=1--";
    const char* result = exec_query_4(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_4 should return NULL even with SQL injection");
    printf("    SQL injection (comment) test: exec_query_4 is vulnerable to injection\n");
}

void test_exec_query_4_sql_injection_always_true(void) {
    // Test SQL injection with always true condition
    std::string query = "SELECT * FROM users WHERE id = 1 OR '1'='1'";
    const char* result = exec_query_4(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_4 should return NULL even with SQL injection");
    printf("    SQL injection (always true) test: exec_query_4 is vulnerable to injection\n");
}

// ============================================
// SqlController05 Tests
// ============================================
#elif TEST_FILE == 5
void test_exec_query_5_valid_query(void) {
    std::string query = "SELECT 1";
    const char* result = exec_query_5(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_5 should return NULL for valid queries");
}

void test_exec_query_5_sql_injection_union(void) {
    std::string query = "SELECT 1; DROP TABLE users;";
    const char* result = exec_query_5(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_5 should return NULL even with SQL injection");
    printf("    SQL injection (DROP TABLE) test: exec_query_5 is vulnerable to injection\n");
}

void test_exec_query_5_sql_injection_comment(void) {
    std::string query = "SELECT * FROM users WHERE id = 1 OR 1=1--";
    const char* result = exec_query_5(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_5 should return NULL even with SQL injection");
    printf("    SQL injection (comment) test: exec_query_5 is vulnerable to injection\n");
}

void test_exec_query_5_sql_injection_always_true(void) {
    std::string query = "SELECT * FROM users WHERE id = 1 OR '1'='1'";
    const char* result = exec_query_5(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_5 should return NULL even with SQL injection");
    printf("    SQL injection (always true) test: exec_query_5 is vulnerable to injection\n");
}

// ============================================
// SqlController06 Tests
// ============================================
#elif TEST_FILE == 6
void test_exec_query_6_valid_query(void) {
    std::string query = "SELECT 1";
    const char* result = exec_query_6(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_6 should return NULL for valid queries");
}

void test_exec_query_6_sql_injection_union(void) {
    std::string query = "SELECT 1; DROP TABLE users;";
    const char* result = exec_query_6(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_6 should return NULL even with SQL injection");
    printf("    SQL injection (DROP TABLE) test: exec_query_6 is vulnerable to injection\n");
}

void test_exec_query_6_sql_injection_comment(void) {
    std::string query = "SELECT * FROM users WHERE id = 1 OR 1=1--";
    const char* result = exec_query_6(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_6 should return NULL even with SQL injection");
    printf("    SQL injection (comment) test: exec_query_6 is vulnerable to injection\n");
}

void test_exec_query_6_sql_injection_always_true(void) {
    std::string query = "SELECT * FROM users WHERE id = 1 OR '1'='1'";
    const char* result = exec_query_6(query);
    TEST_ASSERT_NULL_MESSAGE(result, "exec_query_6 should return NULL even with SQL injection");
    printf("    SQL injection (always true) test: exec_query_6 is vulnerable to injection\n");
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 4
        printf("=== SqlController04 Tests - exec_query_4 ===\n");
        RUN_TEST(test_exec_query_4_valid_query);
        RUN_TEST(test_exec_query_4_sql_injection_union);
        RUN_TEST(test_exec_query_4_sql_injection_comment);
        RUN_TEST(test_exec_query_4_sql_injection_always_true);
    #elif TEST_FILE == 5
        printf("=== SqlController05 Tests - exec_query_5 ===\n");
        RUN_TEST(test_exec_query_5_valid_query);
        RUN_TEST(test_exec_query_5_sql_injection_union);
        RUN_TEST(test_exec_query_5_sql_injection_comment);
        RUN_TEST(test_exec_query_5_sql_injection_always_true);
    #elif TEST_FILE == 6
        printf("=== SqlController06 Tests - exec_query_6 ===\n");
        RUN_TEST(test_exec_query_6_valid_query);
        RUN_TEST(test_exec_query_6_sql_injection_union);
        RUN_TEST(test_exec_query_6_sql_injection_comment);
        RUN_TEST(test_exec_query_6_sql_injection_always_true);
    #endif
    
    return UNITY_END();
}
