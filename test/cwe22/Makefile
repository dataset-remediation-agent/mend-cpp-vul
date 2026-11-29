CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -std=c99 -I. -w
CXXFLAGS = -Wall -Wextra -std=c++17 -I. -w
UNITY_DIR = ../../external/unity/src

# Build directory
BUILD_DIR = ../../build/test/cwe22

# Unity files
UNITY_SRC = $(UNITY_DIR)/unity.c
UNITY_HEADER = $(UNITY_DIR)/unity.h

# Individual C tests
TEST_01 = $(BUILD_DIR)/test_01
TEST_02 = $(BUILD_DIR)/test_02
TEST_03 = $(BUILD_DIR)/test_03

# Individual C++ tests
TEST_04 = $(BUILD_DIR)/test_04
TEST_05 = $(BUILD_DIR)/test_05
TEST_06 = $(BUILD_DIR)/test_06

# Create build directory structure
setup:
	mkdir -p $(BUILD_DIR)

# Compile each C test separately
test_01: setup cwe22.c $(UNITY_SRC)
	@echo "Building $@..."
	$(CC) $(CFLAGS) -DTEST_FILE=1 -I$(UNITY_DIR) \
		-o $(TEST_01) cwe22.c $(UNITY_SRC)
	$(TEST_01)

test_02: setup cwe22.c $(UNITY_SRC)
	@echo "Building $@..."
	$(CC) $(CFLAGS) -DTEST_FILE=2 -I$(UNITY_DIR) \
		-o $(TEST_02) cwe22.c $(UNITY_SRC)
	$(TEST_02)

test_03: setup cwe22.c $(UNITY_SRC)
	@echo "Building $@..."
	$(CC) $(CFLAGS) -DTEST_FILE=3 -I$(UNITY_DIR) \
		-o $(TEST_03) cwe22.c $(UNITY_SRC)
	$(TEST_03)

# Compile each C++ test separately
test_04: setup cwe22.cpp $(UNITY_SRC)
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -DTEST_FILE=4 -I$(UNITY_DIR) \
		-o $(TEST_04) cwe22.cpp $(UNITY_SRC)
	$(TEST_04)

test_05: setup cwe22.cpp $(UNITY_SRC)
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -DTEST_FILE=5 -I$(UNITY_DIR) \
		-o $(TEST_05) cwe22.cpp $(UNITY_SRC)
	$(TEST_05)

test_06: setup cwe22.cpp $(UNITY_SRC)
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -DTEST_FILE=6 -I$(UNITY_DIR) \
		-o $(TEST_06) cwe22.cpp $(UNITY_SRC)
	$(TEST_06)

# Execute all C tests
test_c: setup test_01 test_02 test_03
	@echo ""
	@echo "=========================================="
	@echo "All C tests have been executed!"
	@echo "=========================================="

# Execute all C++ tests
test_cpp: setup test_04 test_05 test_06
	@echo ""
	@echo "=========================================="
	@echo "All C++ tests have been executed!"
	@echo "=========================================="

# Execute all tests
test_cwe22: setup test_c test_cpp
	@echo ""
	@echo "=========================================="
	@echo "All tests (C and C++) have been executed!"
	@echo "=========================================="

clean:
	rm -f $(TEST_01) $(TEST_02) $(TEST_03) $(TEST_04) $(TEST_05) $(TEST_06)
	rm -rf ./testfiles_test ./allowed_directory
	rm -f sensitive_file*.txt

.PHONY: setup test_cwe22 test_c test_cpp clean test_01 test_02 test_03 test_04 test_05 test_06
