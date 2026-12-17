# OQubit

<p align="center">
  <strong>Open-Source Quantum Computing Simulation Library</strong>
  <br>
  A native quantum computing simulation library written in C, with multi-language API bindings.
</p>

<p align="center">
  <a href="https://github.com/priyamghosh2009/OQubit">
    <img src="https://img.shields.io/badge/GitHub-OQubit-black?logo=github" alt="GitHub Repository">
  </a>
  <a href="https://github.com/priyamghosh2009/OQubit/blob/main/LICENSE">
    <img src="https://img.shields.io/badge/License-MIT-green.svg" alt="MIT License">
  </a>
  <img src="https://img.shields.io/badge/Version-0.4.0-blue.svg" alt="Version">
  <img src="https://img.shields.io/badge/Core-C-blue.svg?logo=c" alt="C">
  <img src="https://img.shields.io/badge/C++-Bindings-blue.svg?logo=cplusplus" alt="C++">
  <img src="https://img.shields.io/badge/Python-C%20API-yellow.svg?logo=python" alt="Python">
  <img src="https://img.shields.io/badge/Platform-Linux%20%7C%20Windows%20%7C%20macOS-lightgrey.svg" alt="Platforms">
</p>

---

## Overview

**OQubit** is an open-source quantum computing simulation library written primarily in C, designed for representing quantum states and performing fundamental quantum computing operations.

OQubit provides a native C implementation alongside language bindings for C++, Python, and an expanding multi-language ecosystem.

The project uses a native computational foundation to provide quantum simulation capabilities to applications written in different programming languages.

OQubit focuses on:

- Lightweight quantum simulation.
- Complex-valued mathematical computation.
- Native memory management.
- Quantum state representation and manipulation.
- Extensible language bindings.
- Cross-platform development.

## Features

- **Native C Library:** Quantum simulation functionality implemented in C.
- **C++ API:** C++ wrappers built on top of the native C API.
- **Python Integration:** Native Python extension using the Python C API.
- **Qubit Representation:** Complex probability amplitude-based quantum state representation.
- **State Vector Simulation:** Representation and manipulation of multi-qubit quantum systems.
- **Quantum Gates:** Mathematical representation and application of quantum gate operations.
- **Probability Calculations:** Computational basis probability calculations.
- **Complex Matrices:** Complex-valued matrix representation and mathematical operations.
- **Quantum Algorithms:** Implementations of algorithms including Bell State, Deutsch, Deutsch-Jozsa, and Bernstein-Vazirani.
- **Memory Management:** Native memory allocation and resource management.
- **Cross-Platform:** Designed for Linux, Windows, and macOS.

## Language Support

| Language | Integration | Status |
|---|---|---|
| C | Native implementation | Available |
| C++ | C++ API wrappers | Available |
| Python | Python C API | Available |

## Installation

### Requirements

- Clang compiler.
- C99-compatible C compiler support.
- C++17-compatible compiler.
- Python 3.
- Python development headers.
- GNU Make.
- LLVM tools.
- `pip` and `setuptools`.

### Clone the Repository

```bash
git clone https://github.com/priyamghosh2009/OQubit.git
cd OQubit
```

### Build the C++ API

```bash
make CXX_build
```

### Build the Python Extension

```bash
make python
```

### Install OQubit for Python

```bash
python -m pip install -e .
```

## Examples and Documentation

OQubit includes examples and educational resources to help developers understand and use the library.

- **C Examples:** Explore native C implementations in [examples/C](examples/C/).
- **C++ Examples:** Explore C++ API usage in [examples/C++](examples/C++/).
- **Python Notebooks:** Explore Python demonstrations in [examples/Python Notebook](<examples/Python Notebook>).
- **API Reference:** Refer to the public C headers and language-specific interfaces.

## Supported Platforms

| Operating System | Support |
|---|---|
| Linux | Supported |
| Windows | Supported |
| macOS | Supported |

## Building from Source

OQubit includes Makefile targets for common development operations.

| Command | Description |
|---|---|
| `make python` | Build the Python extension |
| `make CXX_build` | Build the C++ API and examples |
| `make build` | Build distribution packages |
| `make clean` | Remove generated build artifacts |

## Contributing

Contributions to OQubit are welcome.

You can contribute through:

- Reporting bugs and issues.
- Suggesting new features.
- Improving documentation.
- Submitting code improvements.
- Developing additional language bindings.
- Testing compatibility across supported platforms.

For significant changes, please open an issue before submitting a pull request.

## License

OQubit is released under the **MIT License**.

See [LICENSE](LICENSE) for the complete license terms.

## Author

**Priyam Ghosh**

- GitHub: [@priyamghosh2009](https://github.com/priyamghosh2009)
- ORCID: [0009-0006-8619-349X](https://orcid.org/0009-0006-8619-349X)

---

<p align="center">
  <strong>OQubit</strong>
  <br>
  Open-Source Quantum Computing Simulation.
</p>