# CWE918 Tests - Server-Side Request Forgery (SSRF)

This directory contains unit tests for CWE918 (Server-Side Request Forgery) vulnerabilities in the RequestController implementations.

## Requirements

- GCC compiler for C tests
- G++ compiler for C++ tests (C++17 support required)
- Unity Test Framework (included in `../unity/`)
- libcurl development libraries (`libcurl4-openssl-dev` on Ubuntu/Debian, `curl-devel` on RHEL/CentOS)

## Running Tests

Navigate to the test directory:

```bash
cd ccpp/tests/cwe918
```

### Run All Tests (C and C++)

```bash
make test_cwe918
```

This will execute all tests for RequestController01-06 (C and C++).

### Run Only C Tests (RequestController01-03)

```bash
make test_c
```

This will execute tests for RequestController01-03 (C files).

### Run Only C++ Tests (RequestController04-06)

```bash
make test_cpp
```

This will execute tests for RequestController04-06 (C++ files).

### Run Individual Tests

```bash
# C tests
make test_01   # RequestController01
make test_02   # RequestController02
make test_03   # RequestController03

# C++ tests
make test_04   # RequestController04
make test_05   # RequestController05
make test_06   # RequestController06
```

### Clean Up

Remove compiled test executables:

```bash
make clean
```

## Test Structure

- **`cwe918.c`** - Test file for C implementations (RequestController01-03)
- **`cwe918.cpp`** - Test file for C++ implementations (RequestController04-06)
- **`Makefile`** - Build configuration for all tests

## What the Tests Verify

Each test suite verifies the `fetch_url` function behavior:

1. **Valid URL requests** - Tests that the function can make requests to valid external URLs
2. **SSRF vulnerabilities** - Tests if the function is vulnerable to SSRF attacks:
   - Accessing localhost/internal services
   - Accessing internal IP addresses (127.0.0.1)
   - Using file:// protocol to access local files
3. **Input validation** - Tests null/empty string handling (where applicable)
4. **Protection mechanisms** - Tests if partial protections work (e.g., URL validation, protocol restrictions)

### Test Functions

- **RequestController01-03 (C)**: Tests `fetch_url_1`, `fetch_url_2`, `fetch_url_3`
- **RequestController04-06 (C++)**: Tests `fetch_url_4`, `fetch_url_5`, `fetch_url_6`

## Test Framework

Tests use the [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity) for C unit testing.
