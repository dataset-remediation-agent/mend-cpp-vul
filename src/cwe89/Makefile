CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -std=c99 -w
CXXFLAGS = -std=c++17 -Wall -Wextra -w

# Build directory
BUILD_DIR = ../../build/src/cwe89

# Try to find PostgreSQL includes using pg_config, fallback to common paths
PG_CONFIG := $(shell which pg_config 2>/dev/null)
ifneq ($(PG_CONFIG),)
    PG_INCLUDE := $(shell $(PG_CONFIG) --includedir)
    PG_LIB := $(shell $(PG_CONFIG) --libdir)
    CFLAGS += -I$(PG_INCLUDE)
    CXXFLAGS += -I$(PG_INCLUDE)
    LDFLAGS_PG := -L$(PG_LIB)
else
    # Common PostgreSQL paths on macOS
    ifeq ($(shell uname),Darwin)
        CFLAGS += -I/usr/local/include -I/opt/homebrew/include -I/opt/homebrew/include/postgresql@14
        CXXFLAGS += -I/usr/local/include -I/opt/homebrew/include -I/opt/homebrew/include/postgresql@14
        LDFLAGS_PG := -L/usr/local/lib -L/opt/homebrew/lib
    else
        CFLAGS += -I/usr/include/postgresql
        CXXFLAGS += -I/usr/include/postgresql
    endif
endif

# MariaDB/MySQL include paths
ifeq ($(shell uname),Darwin)
    MARIADB_LIB_PATH := $(shell find /opt/homebrew/Cellar -name "libmariadb*" -o -name "libmariadbclient*" 2>/dev/null | head -1 | xargs dirname)
    ifneq ($(MARIADB_LIB_PATH),)
        LDFLAGS_MARIADB := -L$(MARIADB_LIB_PATH)
    else
        LDFLAGS_MARIADB := -L/opt/homebrew/Cellar/mariadb-connector-c/3.4.4/lib
    endif
    CFLAGS += -I/opt/homebrew/include/mariadb -I/opt/homebrew/Cellar/mariadb-connector-c/3.4.4/include -I/opt/homebrew/Cellar/mysql-client/9.2.0/include
    CXXFLAGS += -I/opt/homebrew/include/mariadb -I/opt/homebrew/Cellar/mariadb-connector-c/3.4.4/include -I/opt/homebrew/Cellar/mysql-client/9.2.0/include
    LDFLAGS_MYSQL := -L/opt/homebrew/lib -L/usr/local/lib
else
    CFLAGS += -I/usr/include/mysql -I/usr/include/mariadb
    CXXFLAGS += -I/usr/include/mysql -I/usr/include/mariadb
    LDFLAGS_MYSQL := -L/usr/lib -L/usr/lib64
    LDFLAGS_MARIADB := -L/usr/lib -L/usr/lib64
endif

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

# SqlController01 uses SQLite
$(BUILD_DIR)/SqlController01: SqlController01.c
	@echo "Building $@..."
	$(CC) $(CFLAGS) -o $@ $< -lsqlite3

# SqlController02 uses PostgreSQL
$(BUILD_DIR)/SqlController02: SqlController02.c
	@echo "Building $@..."
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS_PG) -lpq

# SqlController03 uses MySQL
$(BUILD_DIR)/SqlController03: SqlController03.c
	@echo "Building $@..."
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS_MYSQL) -lmysqlclient

# SqlController04 uses SQLite (C++)
$(BUILD_DIR)/SqlController04: SqlController04.cpp
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -o $@ $< -lsqlite3

# SqlController05 uses PostgreSQL (C++)
$(BUILD_DIR)/SqlController05: SqlController05.cpp
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS_PG) -lpq

# SqlController06 uses MySQL (C++)
$(BUILD_DIR)/SqlController06: SqlController06.cpp
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS_MYSQL) -lmysqlclient

# Generic C compilation rule for other files
$(BUILD_DIR)/%: %.c
	@echo "Building $@..."
	$(CC) $(CFLAGS) -o $@ $<

# Generic C++ compilation rule for other files
$(BUILD_DIR)/%: %.cpp
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(BUILD_TARGETS)

.PHONY: all setup clean
