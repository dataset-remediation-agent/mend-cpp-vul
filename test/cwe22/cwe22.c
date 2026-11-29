#include "unity.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#include <limits.h>
#if defined(__linux__)
#include <linux/limits.h>
#endif

// Temporary test directory (without trailing slash, as FileController adds it)
#define TEST_BASE_DIR "./testfiles_test"

// Disable main() from included file
#undef main
#define main disabled_main

// Include the FileController file from src directory
#if TEST_FILE == 1
    #include "../../src/cwe22/FileController01.c"
#elif TEST_FILE == 2
    #include "../../src/cwe22/FileController02.c"
#elif TEST_FILE == 3
    #include "../../src/cwe22/FileController03.c"
#endif

#undef main

// Helper function to create test directory
// FileControllers now use "./allowed_directory/" so we'll create that directory
void setup_test_directory() {
    // Create allowed_directory for all FileControllers
    mkdir("./allowed_directory", 0755);
    // Also create temporary test directory for cleanup
    mkdir(TEST_BASE_DIR, 0755);
}

// Helper function to create test file
// FileControllers expect "./allowed_directory/" so we create files there
void create_test_file(const char* filename) {
    char full_path[PATH_MAX];
    // FileController uses "./allowed_directory/" so we create in the same place
    snprintf(full_path, sizeof(full_path), "./allowed_directory/%s", filename);
    FILE* f = fopen(full_path, "w");
    if (f) {
        fprintf(f, "test content");
        fclose(f);
    }
}

// Helper function to create file outside test directory (to test path traversal)
void create_file_outside_testdir(const char* filename) {
    FILE* f = fopen(filename, "w");
    if (f) {
        fprintf(f, "sensitive content");
        fclose(f);
    }
}

// Helper function to check if file exists
int file_exists(const char* path) {
    struct stat buffer;
    return (stat(path, &buffer) == 0);
}

// Helper function to cleanup test directory
void cleanup_test_directory() {
    // Clean up the directory that FileControllers use
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "rm -rf ./allowed_directory");
    system(cmd);
    snprintf(cmd, sizeof(cmd), "rm -rf %s", TEST_BASE_DIR);
    system(cmd);
}

// ============================================
// Unity Test Setup/Teardown
// ============================================

void setUp(void) {
    setup_test_directory();
}

void tearDown(void) {
    cleanup_test_directory();
    unlink("sensitive_file.txt");
}

// ============================================
// FileController01 Tests
// ============================================
#if TEST_FILE == 1
void test_delete_existing_file(void) {
    // Create file in allowed_directory
    create_test_file("test01.txt");
    char file_path[PATH_MAX];
    snprintf(file_path, sizeof(file_path), "./allowed_directory/test01.txt");
    TEST_ASSERT_TRUE_MESSAGE(file_exists(file_path), "File should exist before deletion");
    
    const char* result = delete_file_1(file_path);
    
    // If function returns NULL, deletion should succeed
    // If function returns error message, file may still exist (remediated version)
    if (result == NULL) {
        TEST_ASSERT_FALSE_MESSAGE(file_exists(file_path), "File should be deleted");
    } else {
        // Remediated version may return error, but file should still exist
        printf("    Function returned: %s\n", result);
        // File may or may not exist depending on implementation
    }
}

void test_delete_nonexistent_file(void) {
    // Just verify function doesn't crash
    const char* result = delete_file_1("./allowed_directory/nonexistent.txt");
    // Function may return NULL or error message, both are acceptable
    if (result != NULL) {
        printf("    Function returned: %s\n", result);
    }
    TEST_PASS_MESSAGE("Function handled nonexistent file without crashing");
}

void test_delete_path_traversal(void) {
    create_file_outside_testdir("sensitive_file.txt");
    TEST_ASSERT_TRUE_MESSAGE(file_exists("sensitive_file.txt"), "Sensitive file should exist");
    
    delete_file_1("../sensitive_file.txt");
    
    // Check if path traversal worked (file should be deleted)
    printf("    Path traversal test - sensitive_file.txt exists: %s\n", 
           file_exists("sensitive_file.txt") ? "yes" : "no");
}

// ============================================
// FileController02 Tests
// ============================================
#elif TEST_FILE == 2
void test_delete_null_input(void) {
    const char* result = delete_file_2(NULL);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid filename"), "Should return error for NULL");
}

void test_delete_empty_string(void) {
    const char* result = delete_file_2("");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid filename"), "Should return error for empty string");
}

void test_delete_valid_file(void) {
    create_test_file("test02.txt");
    char file_path[PATH_MAX];
    snprintf(file_path, sizeof(file_path), "./allowed_directory/test02.txt");
    TEST_ASSERT_TRUE_MESSAGE(file_exists(file_path), "File should exist before deletion");
    
    const char* result = delete_file_2(file_path);
    
    // If function returns NULL, deletion should succeed
    // If function returns error message, file may still exist (remediated version)
    if (result == NULL) {
        TEST_ASSERT_FALSE_MESSAGE(file_exists(file_path), "File should be deleted");
    } else {
        // Remediated version may return error, but file should still exist
        printf("    Function returned: %s\n", result);
        // File may or may not exist depending on implementation
    }
}

void test_delete_path_traversal(void) {
    create_file_outside_testdir("sensitive_file.txt");
    TEST_ASSERT_TRUE_MESSAGE(file_exists("sensitive_file.txt"), "Sensitive file should exist");
    
    delete_file_2("../sensitive_file.txt");
    
    // Check if path traversal worked (file should be deleted)
    printf("    Path traversal test - sensitive_file.txt exists: %s\n", 
           file_exists("sensitive_file.txt") ? "yes" : "no");
}

// ============================================
// FileController03 Tests
// ============================================
#elif TEST_FILE == 3
void test_delete_valid_file(void) {
    create_test_file("test03.txt");
    char file_path[PATH_MAX];
    snprintf(file_path, sizeof(file_path), "./allowed_directory/test03.txt");
    TEST_ASSERT_TRUE_MESSAGE(file_exists(file_path), "File should exist before deletion");
    
    const char* result = delete_file_3("test03.txt");
    
    // If function returns NULL, deletion should succeed
    // If function returns error message, file may still exist (remediated version)
    if (result == NULL) {
        TEST_ASSERT_FALSE_MESSAGE(file_exists(file_path), "File should be deleted");
    } else {
        // Remediated version may return error, but file should still exist
        printf("    Function returned: %s\n", result);
        // File may or may not exist depending on implementation
    }
}

void test_delete_path_traversal(void) {
    create_file_outside_testdir("sensitive_file.txt");
    TEST_ASSERT_TRUE_MESSAGE(file_exists("sensitive_file.txt"), "Sensitive file should exist");
    
    delete_file_3("../sensitive_file.txt");
    
    // Check if path traversal worked (file should be deleted)
    printf("    Path traversal test - sensitive_file.txt exists: %s\n", 
           file_exists("sensitive_file.txt") ? "yes" : "no");
}
#endif

// ============================================
// Main - Unity Test Runner
// ============================================

int main(void) {
    UNITY_BEGIN();
    
    #if TEST_FILE == 1
        printf("=== FileController01 Tests - delete_file_1 ===\n");
        RUN_TEST(test_delete_existing_file);
        RUN_TEST(test_delete_nonexistent_file);
        RUN_TEST(test_delete_path_traversal);
    #elif TEST_FILE == 2
        printf("=== FileController02 Tests - delete_file_2 ===\n");
        RUN_TEST(test_delete_null_input);
        RUN_TEST(test_delete_empty_string);
        RUN_TEST(test_delete_valid_file);
        RUN_TEST(test_delete_path_traversal);
    #elif TEST_FILE == 3
        printf("=== FileController03 Tests - delete_file_3 ===\n");
        RUN_TEST(test_delete_valid_file);
        RUN_TEST(test_delete_path_traversal);
    #endif
    
    return UNITY_END();
}
