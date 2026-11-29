# CWE89 Tests - SQL Injection

This directory contains unit tests for CWE89 (SQL Injection) vulnerabilities in the FileController implementations.

## Requirements

- GCC compiler for C tests
- G++ compiler for C++ tests (C++17 support required)
- Unity Test Framework (included in `../unity/`)
- Database libraries:
  - SQLite3 (`libsqlite3-dev`)
  - PostgreSQL (`libpq-dev`)
  - MySQL/MariaDB (`libmysqlclient-dev` or `libmariadb-dev`)
  - Boost MySQL (for FileController07, if using Boost)
  - Qt5 (`qt5-default` or `qtbase5-dev` with `qt5-qmake` and `pkg-config`)

## Running Tests

Navigate to the test directory:

```bash
cd ccpp/tests/cwe89
```

### Run All Tests (C and C++)

```bash
make test_cwe89
```

This will execute all tests for FileController01-12 (C and C++).

### Run Only C Tests (FileController01-05)

```bash
make test_c
```

This will execute tests for FileController01-05 (C files).

### Run Only C++ Tests (FileController06-12)

```bash
make test_cpp
```

This will execute tests for FileController06-12 (C++ files).

### Run Individual Tests

```bash
# C tests
make test_01   # FileController01 (SQLite)
make test_02   # FileController02 (PostgreSQL)
make test_03   # FileController03 (MySQL)
make test_04   # FileController04 (MariaDB)
make test_05   # FileController05 (PostgreSQL)

# C++ tests
make test_06   # FileController06 (SQLite)
make test_07   # FileController07 (Boost MySQL)
make test_08   # FileController08 (Qt5 SQLite)
make test_09   # FileController09 (PostgreSQL)
make test_10   # FileController10 (PostgreSQL)
make test_11   # FileController11 (MySQL)
make test_12   # FileController12 (MySQL)
```

### Clean Up

Remove compiled test executables and test database files:

```bash
make clean
```

## Test Structure

- **`cwe89.c`** - Test file for C implementations (FileController01-05)
- **`cwe89.cpp`** - Test file for C++ implementations (FileController06-12)
- **`Makefile`** - Build configuration for all tests

## What the Tests Verify

Each test suite verifies the `unsafe_exec_query` function behavior:

1. **Valid query execution** - Tests that the function can execute queries with valid user IDs
2. **SQL injection vulnerability (UNION)** - Tests if the function is vulnerable to UNION-based SQL injection attacks
3. **SQL injection vulnerability (comment)** - Tests if the function is vulnerable to comment-based SQL injection (e.g., `1 OR 1=1--`)
4. **SQL injection vulnerability (always true)** - Tests if the function is vulnerable to always-true condition injection (e.g., `1 OR '1'='1'`)

## Test Framework

Tests use the [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity) for C unit testing.

## Note

Some tests may fail to connect to databases if the required database servers are not running or configured. The tests are designed to demonstrate SQL injection vulnerabilities even if database connections fail, as the vulnerable SQL query construction is still visible in the function output.
