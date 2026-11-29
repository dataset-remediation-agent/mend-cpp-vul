# CWE78 Tests - OS Command Injection

This directory contains unit tests for CWE78 (OS Command Injection) vulnerabilities in the FileController implementations.

## Requirements

- GCC compiler for C tests
- G++ compiler for C++ tests (C++17 support required)
- Unity Test Framework (included in `../unity/`)

## Running Tests

Navigate to the test directory:

```bash
cd ccpp/tests/cwe78
```

### Run All Tests (C and C++)

```bash
make test_cwe78
```

This will execute all tests for FileController01-10 (C and C++).

### Run Only C Tests (FileController01-05)

```bash
make test_c
```

This will execute tests for FileController01-05 (C files).

### Run Only C++ Tests (FileController06-10)

```bash
make test_cpp
```

This will execute tests for FileController06-10 (C++ files).

### Run Individual Tests

```bash
# C tests
make test_01   # FileController01
make test_02   # FileController02
make test_03   # FileController03
make test_04   # FileController04
make test_05   # FileController05

# C++ tests
make test_06   # FileController06
make test_07   # FileController07
make test_08   # FileController08
make test_09   # FileController09
make test_10   # FileController10
```

### Clean Up

Remove compiled test executables:

```bash
make clean
```

## Test Structure

- **`cwe78.c`** - Test file for C implementations (FileController01-05)
- **`cwe78.cpp`** - Test file for C++ implementations (FileController06-10)
- **`Makefile`** - Build configuration for all tests

## What the Tests Verify

Each test suite verifies the `unsafe_exec_command` function behavior:

1. **Valid command execution** - Tests that the function can execute safe commands (e.g., `pwd`, `ls`)
2. **Command injection vulnerability** - Tests if the function is vulnerable to command injection attacks (e.g., `pwd; rm -f file`, `pwd && echo injected`)
3. **Input validation** - Tests null/empty string handling (where applicable)
4. **Protection mechanisms** - Tests if partial protections work (e.g., blocking `rm`, length limits, normalization)

## Test Framework

Tests use the [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity) for C unit testing.
