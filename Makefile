# Root Makefile for mend-cpp-vul project
# Builds all CWE subdirectories in src/ and test/

.PHONY: all test clean setup

# Build output directory
BUILD_DIR = build

# Find all subdirectories with Makefiles
SRC_DIRS = $(wildcard src/cwe*/)
TEST_DIRS = $(wildcard test/cwe*/)
ALL_DIRS = $(SRC_DIRS) $(TEST_DIRS)

# Default target: build only source subdirectories (do not build tests)
all: setup
	@for dir in $(SRC_DIRS); do \
		if [ -f $$dir/Makefile ]; then \
			echo "Building $$dir..."; \
			$(MAKE) -C $$dir || exit 1; \
		fi; \
	done

# Create build directory structure
setup:
	@mkdir -p $(BUILD_DIR)
	@for dir in $(SRC_DIRS); do \
		cwe_name=$$(basename $$dir); \
		mkdir -p $(BUILD_DIR)/src/$$cwe_name; \
	done
	@for dir in $(TEST_DIRS); do \
		cwe_name=$$(basename $$dir); \
		mkdir -p $(BUILD_DIR)/test/$$cwe_name; \
	done

# Test target: create build dirs and run tests in test subdirectories
test: setup
	@for dir in $(TEST_DIRS); do \
		if [ -f $$dir/Makefile ]; then \
			echo "Testing $$dir..."; \
			cwe_name=$$(basename $$dir); \
			$(MAKE) -C $$dir test_$$cwe_name || exit 1; \
		fi; \
	done

# Clean all subdirectories
clean:
	@for dir in $(ALL_DIRS); do \
		if [ -f $$dir/Makefile ]; then \
			echo "Cleaning $$dir..."; \
			$(MAKE) -C $$dir clean || true; \
		fi; \
	done
	@echo "Removing build directory..."
	@rm -rf $(BUILD_DIR)

