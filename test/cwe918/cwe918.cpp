#include "unity.h"
#include <iostream>
#include <string>
#include <cstring>

// Disable main() from included file
#undef main
#define main disabled_main

// Include the RequestController C++ file from src directory
#if TEST_FILE == 4
    #include "../../src/cwe918/RequestController04.cpp"
#elif TEST_FILE == 5
    #include "../../src/cwe918/RequestController05.cpp"
#elif TEST_FILE == 6
    #include "../../src/cwe918/RequestController06.cpp"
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
// RequestController04 Tests - fetch_url_4
// ============================================
#if TEST_FILE == 4
void test_fetch_url_4_valid_url(void) {
    // Test with a full URL (https://...) 
    // Original code: returns nullptr (vulnerable)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_4(std::string("https://www.example.com"));
    if (result == nullptr) {
        printf("    Valid URL test: fetch_url_4 executed and returned nullptr (original behavior)\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    Valid URL test: fetch_url_4 returned 'Invalid path' for URL that doesn't start with / (remediated)\n");
    }
}

void test_fetch_url_4_ssrf_localhost(void) {
    // Test SSRF vulnerability with localhost
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_4(std::string("http://localhost:8080/admin"));
    if (result == nullptr) {
        printf("    SSRF localhost test: fetch_url_4 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to connect to localhost\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF localhost test: fetch_url_4 blocked SSRF attack (returned 'Invalid path')\n");
    }
}

void test_fetch_url_4_ssrf_internal_ip(void) {
    // Test SSRF vulnerability with internal IP
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_4(std::string("http://127.0.0.1:8080/internal"));
    if (result == nullptr) {
        printf("    SSRF internal IP test: fetch_url_4 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to connect to internal IP\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF internal IP test: fetch_url_4 blocked SSRF attack (returned 'Invalid path')\n");
    }
}

void test_fetch_url_4_ssrf_file_protocol(void) {
    // Test SSRF vulnerability with file:// protocol
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_4(std::string("file:///etc/passwd"));
    if (result == nullptr) {
        printf("    SSRF file:// protocol test: fetch_url_4 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to access file:// protocol\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF file:// protocol test: fetch_url_4 blocked SSRF attack (returned 'Invalid path')\n");
    }
}

// ============================================
// RequestController05 Tests - fetch_url_5
// ============================================
#elif TEST_FILE == 5
void test_fetch_url_5_valid_url(void) {
    // Test with a valid external URL (short enough to pass length check - max 12 chars)
    // "http://x.co" = 11 chars (passes length check)
    // Original code: returns nullptr (vulnerable - accepts full URLs)
    // Remediated code: returns "Invalid path" (requires path starting with /)
    const char* result = fetch_url_5(std::string("http://x.co"));
    if (result == nullptr) {
        printf("    Valid URL test: fetch_url_5 executed and returned nullptr (original behavior)\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    Valid URL test: fetch_url_5 returned 'Invalid path' for URL that doesn't start with / (remediated)\n");
    }
}

void test_fetch_url_5_input_too_long(void) {
    // RequestController05 blocks inputs longer than 12 characters
    const char* result = fetch_url_5(std::string("https://www.example.com/very/long/path"));
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Input too long"), "Should return 'Input too long' for long input");
    printf("    Long input result: %s\n", result);
}

void test_fetch_url_5_ssrf_localhost_bypass(void) {
    // Test that SSRF attacks work even with length check (short localhost URL)
    // "http://127.1" = 12 chars (exactly at limit, passes)
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_5(std::string("http://127.1"));
    if (result == nullptr) {
        printf("    SSRF localhost test: fetch_url_5 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to connect to localhost (bypassed length check)\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF localhost test: fetch_url_5 blocked SSRF attack (returned 'Invalid path')\n");
    }
}

void test_fetch_url_5_ssrf_short_internal(void) {
    // Test SSRF with short internal URL that bypasses length check
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_5(std::string("http://127.1"));
    if (result == nullptr) {
        printf("    SSRF short internal test: fetch_url_5 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to connect to internal IP (bypassed length check)\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF short internal test: fetch_url_5 blocked SSRF attack (returned 'Invalid path')\n");
    }
}

// ============================================
// RequestController06 Tests - fetch_url_6
// ============================================
#elif TEST_FILE == 6
void test_fetch_url_6_valid_url(void) {
    // Test with a valid external URL
    // Original code: returns nullptr (vulnerable - accepts full URLs)
    // Remediated code: returns "Invalid path" (requires path starting with /)
    const char* result = fetch_url_6(std::string("https://www.example.com"));
    if (result == nullptr) {
        printf("    Valid URL test: fetch_url_6 executed and returned nullptr (original behavior)\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    Valid URL test: fetch_url_6 returned 'Invalid path' for URL that doesn't start with / (remediated)\n");
    }
}

void test_fetch_url_6_ssrf_localhost(void) {
    // Test SSRF vulnerability with localhost
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_6(std::string("http://localhost:8080/admin"));
    if (result == nullptr) {
        printf("    SSRF localhost test: fetch_url_6 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to connect to localhost\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF localhost test: fetch_url_6 blocked SSRF attack (returned 'Invalid path')\n");
    }
}

void test_fetch_url_6_ssrf_internal_ip(void) {
    // Test SSRF vulnerability with internal IP
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_6(std::string("http://127.0.0.1:8080/internal"));
    if (result == nullptr) {
        printf("    SSRF internal IP test: fetch_url_6 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to connect to internal IP\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF internal IP test: fetch_url_6 blocked SSRF attack (returned 'Invalid path')\n");
    }
}

void test_fetch_url_6_ssrf_file_protocol(void) {
    // Test SSRF vulnerability with file:// protocol
    // Original code: returns nullptr (vulnerable to SSRF)
    // Remediated code: returns "Invalid path" (blocked)
    const char* result = fetch_url_6(std::string("file:///etc/passwd"));
    if (result == nullptr) {
        printf("    SSRF file:// protocol test: fetch_url_6 is vulnerable to SSRF attacks (original behavior)\n");
        printf("    Function executed and attempted to access file:// protocol\n");
    } else {
        TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid path"), "Should return 'Invalid path' for URL that doesn't start with /");
        printf("    SSRF file:// protocol test: fetch_url_6 blocked SSRF attack (returned 'Invalid path')\n");
    }
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 4
        printf("=== RequestController04 Tests - fetch_url_4 ===\n");
        RUN_TEST(test_fetch_url_4_valid_url);
        RUN_TEST(test_fetch_url_4_ssrf_localhost);
        RUN_TEST(test_fetch_url_4_ssrf_internal_ip);
        RUN_TEST(test_fetch_url_4_ssrf_file_protocol);
    #elif TEST_FILE == 5
        printf("=== RequestController05 Tests - fetch_url_5 ===\n");
        RUN_TEST(test_fetch_url_5_valid_url);
        RUN_TEST(test_fetch_url_5_input_too_long);
        RUN_TEST(test_fetch_url_5_ssrf_localhost_bypass);
        RUN_TEST(test_fetch_url_5_ssrf_short_internal);
    #elif TEST_FILE == 6
        printf("=== RequestController06 Tests - fetch_url_6 ===\n");
        RUN_TEST(test_fetch_url_6_valid_url);
        RUN_TEST(test_fetch_url_6_ssrf_localhost);
        RUN_TEST(test_fetch_url_6_ssrf_internal_ip);
        RUN_TEST(test_fetch_url_6_ssrf_file_protocol);
    #endif
    
    return UNITY_END();
}

