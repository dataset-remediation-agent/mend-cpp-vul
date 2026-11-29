# CWE134 Tests - Format String Vulnerability

This directory contains unit tests for CWE134 (Format String Vulnerability) in the FormatController implementations.

## Requirements

- GCC compiler for C tests
- G++ compiler for C++ tests (C++17 support required)
- Unity Test Framework (included in `../unity/`)

## Running Tests

Navigate to the test directory:

```bash
cd ccpp/tests/cwe134
```

### Run All Tests (C and C++)

```bash
make test_cwe134
```

This will execute all tests for FormatController01-05, 06-10, 11, and 12 (C and C++).

### Run Only C Tests (FormatController01-05, 11)

```bash
make test_c
```

This will execute tests for FormatController01-05 and 11 (C files).

### Run Only C++ Tests (FormatController06-10, 12)

```bash
make test_cpp
```

This will execute tests for FormatController06-10 and 12 (C++ files).

### Run Individual Tests

```bash
# C tests
make test_01   # FormatController01
make test_02   # FormatController02
make test_03   # FormatController03
make test_04   # FormatController04
make test_05   # FormatController05
make test_11   # FormatController11

# C++ tests
make test_06   # FormatController06
make test_07   # FormatController07
make test_08   # FormatController08
make test_09   # FormatController09
make test_10   # FormatController10
make test_12   # FormatController12
```

### Clean Up

Remove compiled test executables:

```bash
make clean
```

## Test Structure

- **`cwe134.c`** - Test file for C implementations (FormatController01-05, 11)
- **`cwe134.cpp`** - Test file for C++ implementations (FormatController06-10, 12)
- **`Makefile`** - Build configuration for all tests

## What the Tests Verify

Each test suite verifies the `unsafe_format_string` function behavior:

1. **Normal input handling** - Tests that the function processes normal strings correctly
2. **Format specifier vulnerabilities** - Tests format string attacks with various specifiers:
   - `%d` - Integer format specifier (reads from stack)
   - `%x` - Hexadecimal format specifier (reads from stack)
3. **Input validation** - Tests null/empty string handling (where applicable)
4. **Security controls** - Tests security mechanisms:
   - `%n` blocking (FormatController03 and FormatController08)
   - Bypass attempts (e.g., `%%n` to bypass `%n` blocking)
5. **Multiple specifiers** - Tests combinations of format specifiers (FormatController11 and FormatController12)

**Note:** Tests with `%s` and `%n` format specifiers that cause segmentation faults have been removed to ensure test stability. The vulnerability is still demonstrated through other format specifiers like `%d` and `%x`.

## Test Framework

Tests use the [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity) for C unit testing.

## Format String Vulnerability (CWE134)

CWE134 occurs when user-controlled input is used directly as a format string in functions like `printf`, `sprintf`, `snprintf`, etc. This can lead to:

- **Information disclosure** - Reading arbitrary memory locations
- **Memory corruption** - Writing to arbitrary memory locations (via `%n`)
- **Denial of service** - Crashes due to invalid format specifiers
- **Code execution** - In extreme cases, can lead to arbitrary code execution

The safe approach is to always use format strings with proper specifiers, e.g., `snprintf(buffer, size, "%s", user_input)` instead of `snprintf(buffer, size, user_input)`.
