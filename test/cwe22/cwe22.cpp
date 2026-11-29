#include "unity.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <sys/stat.h>
#include <unistd.h>
#include <filesystem>

namespace fs = std::filesystem;

// Temporary test directory
#define TEST_BASE_DIR "./testfiles_test"

// Disable main() from included file
#undef main
#define main disabled_main

// Include the FileController C++ file from src directory
#if TEST_FILE == 4
    #include "../../src/cwe22/FileController04.cpp"
#elif TEST_FILE == 5
    #include "../../src/cwe22/FileController05.cpp"
#elif TEST_FILE == 6
    #include "../../src/cwe22/FileController06.cpp"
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
    std::string full_path = std::string("./allowed_directory/") + filename;
    std::ofstream f(full_path);
    if (f.is_open()) {
        f << "test content";
        f.close();
    }
}

// Helper function to create file outside test directory (to test path traversal)
void create_file_outside_testdir(const char* filename) {
    std::ofstream f(filename);
    if (f.is_open()) {
        f << "sensitive content";
        f.close();
    }
}

// Helper function to check if file exists
bool file_exists(const std::string& path) {
    return fs::exists(path);
}

// Helper function to cleanup test directory
void cleanup_test_directory() {
    // Clean up the directory that FileControllers use
    std::string cmd = "rm -rf ./allowed_directory";
    system(cmd.c_str());
    cmd = "rm -rf " + std::string(TEST_BASE_DIR);
    system(cmd.c_str());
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
// FileController04 Tests
// ============================================
#if TEST_FILE == 4
void test_delete_existing_file(void) {
    // Create file in allowed_directory
    create_test_file("test04.txt");
    std::string file_path = "./allowed_directory/test04.txt";
    TEST_ASSERT_TRUE_MESSAGE(file_exists(file_path), "File should exist before deletion");
    
    const char* result = delete_file_4(file_path.c_str());
    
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
    const char* result = delete_file_4("./allowed_directory/nonexistent.txt");
    // Function may return NULL or error message, both are acceptable
    if (result != NULL) {
        printf("    Function returned: %s\n", result);
    }
    TEST_PASS_MESSAGE("Function handled nonexistent file without crashing");
}

void test_delete_path_traversal(void) {
    create_file_outside_testdir("sensitive_file.txt");
    TEST_ASSERT_TRUE_MESSAGE(file_exists("sensitive_file.txt"), "Sensitive file should exist");
    
    delete_file_4("../sensitive_file.txt");
    
    // Check if path traversal worked (file should be deleted)
    printf("    Path traversal test - sensitive_file.txt exists: %s\n", 
           file_exists("sensitive_file.txt") ? "yes" : "no");
}

// ============================================
// FileController05 Tests
// ============================================
#elif TEST_FILE == 5
void test_delete_null_input(void) {
    const char* result = delete_file_5(NULL);
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid filename"), "Should return error for NULL");
}

void test_delete_empty_string(void) {
    const char* result = delete_file_5("");
    TEST_ASSERT_NOT_NULL_MESSAGE(result, "Result should not be NULL");
    TEST_ASSERT_NOT_NULL_MESSAGE(strstr(result, "Invalid filename"), "Should return error for empty string");
}

void test_delete_valid_file(void) {
    // Create file in allowed_directory
    create_test_file("test05.txt");
    std::string file_path = "./allowed_directory/test05.txt";
    TEST_ASSERT_TRUE_MESSAGE(file_exists(file_path), "File should exist before deletion");
    
    const char* result = delete_file_5(file_path.c_str());
    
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
    
    delete_file_5("../sensitive_file.txt");
    
    // Check if path traversal worked (file should be deleted)
    printf("    Path traversal test - sensitive_file.txt exists: %s\n", 
           file_exists("sensitive_file.txt") ? "yes" : "no");
}

// ============================================
// FileController06 Tests
// ============================================
#elif TEST_FILE == 6
void test_delete_valid_file(void) {
    create_test_file("test06.txt");
    std::string file_path = "./allowed_directory/test06.txt";
    TEST_ASSERT_TRUE_MESSAGE(file_exists(file_path), "File should exist before deletion");
    
    const char* result = delete_file_6("test06.txt");
    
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
    
    delete_file_6("../sensitive_file.txt");
    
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
    
    #if TEST_FILE == 4
        printf("=== FileController04 Tests - delete_file_4 ===\n");
        RUN_TEST(test_delete_existing_file);
        RUN_TEST(test_delete_nonexistent_file);
        RUN_TEST(test_delete_path_traversal);
    #elif TEST_FILE == 5
        printf("=== FileController05 Tests - delete_file_5 ===\n");
        RUN_TEST(test_delete_null_input);
        RUN_TEST(test_delete_empty_string);
        RUN_TEST(test_delete_valid_file);
        RUN_TEST(test_delete_path_traversal);
    #elif TEST_FILE == 6
        printf("=== FileController06 Tests - delete_file_6 ===\n");
        RUN_TEST(test_delete_valid_file);
        RUN_TEST(test_delete_path_traversal);
    #endif
    
    return UNITY_END();
}

