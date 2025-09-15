# QuikC - Cross-Platform C CLI Tool

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Windows%20%7C%20macOS-lightgrey)]()

A lightweight, cross-platform CLI tool that simplifies C code compilation and execution across Linux, WSL, and Windows.

## Features

- **One-command compilation and execution**
- **Cross-platform compatibility** (Linux, WSL, Windows)
- **Automatic compiler detection** (gcc, clang, MSVC)
- **Educational-friendly output**
- **Minimal dependencies** (pure C)

## Quick Start

```bash
# Build the tool
make

# Compile and run a C file
./build/quikc examples/hello.c

# Compile only (don't run)
./build/quikc --no-run myprogram.c

# Use specific compiler
./build/quikc --compiler clang myprogram.c
```

## Usage

```
quikc [options] <source_file>

Options:
  -h, --help        Show help message
  -v, --version     Show version information
  -c, --compiler    Specify compiler (default: gcc)
  -o, --output      Specify output executable name
  --no-run          Compile only, don't run
  --verbose         Enable verbose output
```

## Building

```bash
# Debug build
make debug

# Release build
make release

# Clean build files
make clean

# Run tests
make test
```

## Platform Support

- **Linux**: Native support with gcc/clang
- **WSL**: Full Linux compatibility
- **Windows**: MinGW-w64, MSYS2, or Visual Studio

## Installation

### Prerequisites
Install a C compiler:
- **Linux/WSL**: `sudo apt install gcc` or `sudo apt install clang`
- **Windows**: Install [MinGW-w64](https://www.mingw-w64.org/) or [Visual Studio](https://visualstudio.microsoft.com/)
- **macOS**: `xcode-select --install`

### Build from Source
```bash
git clone https://github.com/yourusername/quikc.git
cd quikc
make
```

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Submit a pull request

## License

MIT License - see [LICENSE](LICENSE) file for details.