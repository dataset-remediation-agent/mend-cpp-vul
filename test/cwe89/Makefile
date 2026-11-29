CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -std=c99 -I. -w
CXXFLAGS = -Wall -Wextra -std=c++17 -I. -w
UNITY_DIR = ../../external/unity/src

# Build directory
BUILD_DIR = ../../build/test/cwe89

# Unity files
UNITY_SRC = $(UNITY_DIR)/unity.c
UNITY_HEADER = $(UNITY_DIR)/unity.h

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
    # Boost paths
    BOOST_PREFIX := $(shell brew --prefix boost 2>/dev/null || echo "/opt/homebrew")
    CXXFLAGS += -I$(BOOST_PREFIX)/include -I/opt/homebrew/Cellar/boost/1.88.0/include
    LDFLAGS_BOOST := -L$(BOOST_PREFIX)/lib
    # OpenSSL paths (required by boost::mysql)
    OPENSSL_PREFIX := $(shell brew --prefix openssl 2>/dev/null || echo "/opt/homebrew")
    CXXFLAGS += -I$(OPENSSL_PREFIX)/include
    LDFLAGS_BOOST += -L$(OPENSSL_PREFIX)/lib
    # Qt paths (only for FileController08)
    QT_PREFIX := $(shell brew --prefix qt@5 2>/dev/null || echo "/opt/homebrew/opt/qt@5")
    QT_CELLAR := $(shell find /opt/homebrew/Cellar/qt@5 -maxdepth 1 -type d -name "[0-9]*" 2>/dev/null | head -1)
    ifneq ($(QT_CELLAR),)
        QT_INCLUDES := -I$(QT_CELLAR)/lib/QtSql.framework/Headers -I$(QT_CELLAR)/lib/QtCore.framework/Headers -I$(QT_CELLAR)/include
        LDFLAGS_QT := -F$(QT_CELLAR)/lib -framework QtSql -framework QtCore
    else
        QT_INCLUDES := -I$(QT_PREFIX)/include
        LDFLAGS_QT := -L$(QT_PREFIX)/lib -lQt5Sql -lQt5Core
    endif
else
    CFLAGS += -I/usr/include/mysql -I/usr/include/mariadb
    CXXFLAGS += -I/usr/include/mysql -I/usr/include/mariadb
    LDFLAGS_MYSQL := -L/usr/lib -L/usr/lib64
    LDFLAGS_MARIADB := -L/usr/lib -L/usr/lib64
    CXXFLAGS += -I/usr/include/boost
    LDFLAGS_BOOST := -L/usr/lib -L/usr/lib64
endif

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
test_01: setup cwe89.c $(UNITY_SRC)
	@echo "Building $@..."
	$(CC) $(CFLAGS) -DTEST_FILE=1 -I$(UNITY_DIR) \
		-o $(TEST_01) cwe89.c $(UNITY_SRC) -lsqlite3
	$(TEST_01)

test_02: setup cwe89.c $(UNITY_SRC)
	@echo "Building $@..."
	$(CC) $(CFLAGS) -DTEST_FILE=2 -I$(UNITY_DIR) \
		-o $(TEST_02) cwe89.c $(UNITY_SRC) $(LDFLAGS_PG) -lpq
	$(TEST_02)

test_03: setup cwe89.c $(UNITY_SRC)
	@echo "Building $@..."
	$(CC) $(CFLAGS) -DTEST_FILE=3 -I$(UNITY_DIR) \
		-o $(TEST_03) cwe89.c $(UNITY_SRC) $(LDFLAGS_MYSQL) -lmysqlclient
	$(TEST_03)

# Compile each C++ test separately
test_04: setup cwe89.cpp $(UNITY_SRC)
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -DTEST_FILE=4 -I$(UNITY_DIR) \
		-o $(TEST_04) cwe89.cpp $(UNITY_SRC) -lsqlite3
	$(TEST_04)

test_05: setup cwe89.cpp $(UNITY_SRC)
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -DTEST_FILE=5 -I$(UNITY_DIR) \
		-o $(TEST_05) cwe89.cpp $(UNITY_SRC) $(LDFLAGS_PG) -lpq
	$(TEST_05)

test_06: setup cwe89.cpp $(UNITY_SRC)
	@echo "Building $@..."
	$(CXX) $(CXXFLAGS) -DTEST_FILE=6 -I$(UNITY_DIR) \
		-o $(TEST_06) cwe89.cpp $(UNITY_SRC) $(LDFLAGS_MYSQL) -lmysqlclient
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
test_cwe89: setup test_c test_cpp
	@echo ""
	@echo "=========================================="
	@echo "All tests (C and C++) have been executed!"
	@echo "=========================================="

clean:
	rm -f $(TEST_01) $(TEST_02) $(TEST_03) $(TEST_04) $(TEST_05) $(TEST_06)
	rm -f /tmp/application.db /tmp/test_unsafe.db /tmp/test_safe.db

.PHONY: setup test_cwe89 test_c test_cpp clean test_01 test_02 test_03 test_04 test_05 test_06
