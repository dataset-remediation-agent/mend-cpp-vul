# C/C++ Vulnerability Test Project

This project contains test code for various Common Weakness Enumerations (CWEs) in C and C++.

## Project Structure

```
mend-cpp-vul/
├── build/              # Build output directory (executables)
│   ├── src/            # Compiled source executables
│   │   ├── cwe22/
│   │   ├── cwe78/
│   │   └── cwe89/
│   └── test/           # Compiled test executables
│       ├── cwe22/
│       ├── cwe78/
│       └── cwe89/
├── external/           # Third-party dependencies
│   └── unity/          # Unity test framework
├── src/                # Source code only
│   ├── cwe22/          # Path Traversal vulnerabilities
│   ├── cwe78/          # OS Command Injection
│   └── cwe89/          # SQL Injection
├── test/               # Test code
│   ├── cwe22/
│   ├── cwe78/
│   └── cwe89/
├── Makefile            # Root build file
└── README.md
```

## Build System

The project uses Make for building. All compiled executables are placed in the `build/` directory, keeping source directories clean.

### Building

```bash
# Build everything
make

# Build specific CWE category
make -C src/cwe22
make -C src/cwe78
make -C src/cwe89

# Run tests
make test
```

### Cleaning

```bash
# Clean all build artifacts
make clean

# Clean specific directory
make -C src/cwe22 clean
make -C test/cwe22 clean
```

## Best Practices Followed

1. **Separate Build Directory**: All executables are built into `build/` directory
2. **Clean Source Tree**: Source directories contain only source code and Makefiles
3. **External Dependencies**: Third-party libraries are isolated in `external/` directory
4. **Easy Version Control**: The `build/` directory is gitignored
5. **Simple Cleanup**: Run `make clean` or simply delete the `build/` directory

## CWE Categories

- **CWE-22**: Path Traversal (Improper Limitation of a Pathname)
- **CWE-78**: OS Command Injection
- **CWE-89**: SQL Injection

## Testing Framework

This project uses the [Unity Test Framework](http://www.throwtheswitch.org/unity) for unit testing.

## Requirements

- GCC (C compiler)
- G++ (C++ compiler)
- Make
- For CWE-89 tests: SQLite3, PostgreSQL, MySQL/MariaDB, Boost, Qt5

