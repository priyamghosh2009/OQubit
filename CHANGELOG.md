# Changelog

All notable changes to OQubit are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/), and OQubit follows [Semantic Versioning](https://semver.org/).
## [0.4.0] - 2026-12-17

### Added
- Added C++ API wrappers built on top of the native C API.
- Introduced C++ functions for accessing OQubit's native quantum simulation capabilities.
- Added version() as a function

### Changed
- Standardized the compilation toolchain on the Clang compiler.
- Replaced GCC/MSVC-specific compilation workflows with Clang-based builds.

## [0.3.0] - 2026-12-15

### Added
- Added Native C code for measurements of Qubits and StateVectors.
- Added Python wrapper functions implemented using the Python C API.
- Added Support for MacOS 

## [0.2.0] - 2026-12-11

### Added
- Introduced the native C API for OQubit.
- Added Python wrapper functions implemented using the Python C API.
- Added `oqubit.h` as the main public C library header.

### Changed
- Refocused the library architecture around its native C API.
- Platform support is now limited to Windows and Linux.

### Removed
- Temporarily removed quantum algorithm support.
- Temporarily removed quantum circuit support.
- Temporarily removed measurement support.

## [0.1.1] - 2026-09-18

### Fixed
- Fixed package metadata and distribution configuration.
- Fixed PyPI project description formatting.
- Fixed package metadata for author and project information.
- Fixed documentation rendering issues in the package distribution.

### Changed
- Improved package description for PyPI.
- Improved package classifiers and project metadata.
- Improved package keywords for better discoverability.
- Updated release metadata for Python package distributions.

### Documentation
- Improved README and package documentation presentation.
- Updated project metadata and release information.

## [0.1.0] - 2026-09-17

Initial release of OQubit.

### Added

* `Qubit` for representing single-qubit quantum states.
* `StateVector` for multi-qubit quantum states.
* Quantum operator and gate abstractions.
* Single-qubit, controlled, and multi-qubit gates.
* Quantum circuit construction with the `Circuit` API.
* Circuit instructions through the `Instruction` API.
* Quantum measurement and sampling utilities.
* Initial quantum algorithms package.
* Deutsch algorithm.
* Deutsch–Jozsa algorithm.
* Bernstein–Vazirani algorithm.
* Superdense Coding.
* Example notebooks demonstrating OQubit functionality.
* Unit tests for core components, gates, measurements, circuits, and algorithms.
* Initial benchmark suite.
* Project documentation.
* Contributing guidelines.
* Code of Conduct.
* Security Policy.
* `CITATION.cff`.
* Open-source project license.

### Project Structure

* Established the `src/oqubit` Python package layout.
* Organized the project into:

  * `core`
  * `gates`
  * `circuit`
  * `measurement`
  * `algorithms`
* Added dedicated `tests`, `benchmarks`, and `examples` directories.

[0.2.0]: https://github.com/priyamghosh2009/OQubit/releases/tag/v0.2.0
[0.1.1]: https://github.com/priyamghosh2009/OQubit/releases/tag/v0.1.1
[0.1.0]: https://github.com/priyamghosh2009/OQubit/releases/tag/v0.1.0