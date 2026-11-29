# CWE22 Tests - Path Traversal

This directory contains unit tests for CWE22 (Path Traversal) vulnerabilities in the FileController implementations.

## Requirements

- GCC compiler for C tests
- G++ compiler for C++ tests (C++17 support required)
- Unity Test Framework (included in `../unity/`)

## Running Tests

Navigate to the test directory:

```bash
cd ccpp/tests/cwe22
```

### Run All Tests (C and C++)

```bash
make test_cwe22
```

This will execute all tests for FileController01-06 (C and C++).

### Run Only C Tests (FileController01-03)

```bash
make test_c
```

This will execute tests for FileController01-03 (C files from examples directory).

### Run Only C++ Tests (FileController04-06)

```bash
make test_cpp
```

This will execute tests for FileController04-06 (C++ files from examples directory).

### Run Individual Tests

```bash
# C tests (from examples directory)
make test_01   # FileController01.c - delete_file_1
make test_02   # FileController02.c - delete_file_2
make test_03   # FileController03.c - delete_file_3

# C++ tests (from examples directory)
make test_04   # FileController04.cpp - delete_file_4
make test_05   # FileController05.cpp - delete_file_5
make test_06   # FileController06.cpp - delete_file_6
```

### Clean Up

Remove compiled test executables and test directories:

```bash
make clean
```

## Test Structure

- **`cwe22.c`** - Test file for C implementations (FileController01-05)
- **`cwe22.cpp`** - Test file for C++ implementations (FileController06-10)
- **`Makefile`** - Build configuration for all tests

## What the Tests Verify

Each test suite verifies the delete file function behavior:

1. **Valid file deletion** - Tests that the function can delete existing files
2. **Non-existent file handling** - Tests error handling for non-existent files
3. **Path traversal vulnerability** - Tests if the function is vulnerable to path traversal attacks (e.g., `../sensitive_file.txt`)
4. **Input validation** - Tests null/empty string handling (where applicable)

### Test Functions

- **FileController01-03 (C)**: Tests `delete_file_1`, `delete_file_2`, `delete_file_3` from `examples/cwe22/`
- **FileController04-06 (C++)**: Tests `delete_file_4`, `delete_file_5`, `delete_file_6` from `examples/cwe22/`

## Test Framework

Tests use the [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity) for C unit testing.
