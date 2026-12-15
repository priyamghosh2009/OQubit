# OQubit

<p align="center">   <strong>Open-Source Quantum Computing Simulation Library</strong>   <br>   A native quantum computing library written in C, with Python integration. </p>

<p align="center">   <a href="https://github.com/priyamghosh2009/OQubit">     <img src="https://img.shields.io/badge/GitHub-OQubit-black?logo=github" alt="GitHub Repository">   </a>   <a href="https://github.com/priyamghosh2009/OQubit/blob/main/LICENSE">     <img src="https://img.shields.io/badge/License-MIT-green.svg" alt="MIT License">   </a>   <img src="https://img.shields.io/badge/Version-0.3.0-blue.svg" alt="Version">   <img src="https://img.shields.io/badge/Language-C-blue.svg?logo=c" alt="C">   <img src="https://img.shields.io/badge/Python-C%20API-yellow.svg?logo=python" alt="Python">   <img src="https://img.shields.io/badge/Platform-MacOS%20%7C%20Linux%20%7C%20Windows-lightgrey.svg" alt="Platforms"> </p>

---

## Overview

**OQubit** is an open-source quantum computing simulation library written primarily in C, designed for representing quantum states and performing fundamental quantum computing operations.

OQubit provides a native C implementation alongside Python integration through the Python C API, enabling developers to incorporate quantum simulation capabilities into both native applications and Python projects.

The project focuses on lightweight quantum simulation, complex-valued mathematical computation, native memory management, and an extensible foundation for quantum computing development.

OQubit aims to make quantum computing simulation more accessible to developers, students, and researchers while maintaining a native computational foundation.

## Features

- **Native C Library:** Quantum computing simulation functionality implemented in C.
- **Python Integration:** Native Python extension using the Python C API.
- **Qubit Representation:** Complex probability amplitude-based quantum state representation.
- **State Vector Simulation:** Representation and manipulation of multi-qubit quantum systems.
- **Quantum Gates:** Mathematical representation and application of quantum gate operations.
- **Probability Calculations:** Computational basis probability calculations.
- **Complex Matrices:** Complex-valued matrix representation and mathematical operations.
- **Memory Management:** Native memory allocation and resource management.
- **Quantum Algorithms** Algorithms such as Bell State, Deutsch, Deutsch-Jozsa, Bernstein-Vazirani are supported
- **Cross-Platform:** Support for Linux, Windows and Mac.

## Installation

### Requirements

- C11-compatible compiler.
- Python 3.
- Python development headers.
- GNU Make.
- `pip` and `setuptools`.

### Clone the Repository

```bash
git clone https://github.com/priyamghosh2009/OQubit.git
cd OQubit
```

### Build the Python Extension

```bash
make python
```

### Install OQubit

```bash
python -m pip install -e .
```

## Examples and Documentation

OQubit includes examples and educational resources to help developers understand and use the library.

- **C Examples:** Explore native C implementations and usage examples in [C examples](examples/C/).
- **Python Notebooks:** Explore Python-based demonstrations and interactive quantum computing experiments in [Python Notebooks](<examples/Python Notebook>).
- **API Reference:** Refer to the public C header files and Python interface for available functionality.


## Supported Platforms

| Operating System | Support                 |
| :--------------- | :---------------------- |
| Linux            | Supported               |
| Windows          | Supported               |
| MacOS            | Supported               |

## Building from Source

OQubit includes Makefile targets for common development operations.

| Command       | Description                      |
| :------------ | :------------------------------- |
| `make python` | Build the Python extension       |
| `make build`  | Build distribution packages      |
| `make clean`  | Remove generated build artifacts |

## Contributing

Contributions to OQubit are welcome.

You can contribute through:

- Reporting bugs and issues.
- Suggesting new features.
- Improving documentation.
- Submitting code improvements.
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
&#x20; <strong>OQubit</strong>
&#x20; <br>
&#x20; Open Source Quantum Computing Simulation.
</p>
