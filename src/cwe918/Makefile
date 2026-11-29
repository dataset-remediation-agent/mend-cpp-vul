CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -std=c99 -w
CXXFLAGS = -std=c++17 -Wall -Wextra -w

# Build directory
BUILD_DIR = ../../build/src/cwe918

# Automatically find all C and C++ source files
C_SOURCES = $(wildcard *.c)
CPP_SOURCES = $(wildcard *.cpp)

# Generate target names from source files
C_TARGETS = $(C_SOURCES:.c=)
CPP_TARGETS = $(CPP_SOURCES:.cpp=)
TARGETS = $(C_TARGETS) $(CPP_TARGETS)

# Build directory targets
BUILD_TARGETS = $(addprefix $(BUILD_DIR)/,$(TARGETS))

all: setup $(BUILD_TARGETS)

# Create build directory structure
setup:
	mkdir -p $(BUILD_DIR)

# C compilation rules (all need curl)
$(BUILD_DIR)/%: %.c
	@echo "Building $@..."
	$(CC) $(CFLAGS) -o $@ $< -lcurl

# C++ compilation rules (all need curl)
$(BUILD_DIR)/%: %.cpp
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -o $@ $< -lcurl

clean:
	rm -f $(BUILD_TARGETS)

.PHONY: all setup clean

