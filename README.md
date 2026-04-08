# EPUB 3.3 Parser

A modern C++20 library for parsing EPUB 3.3 documents following W3C specifications.

## Features

- **EPUB 3.3 Compliant**: Follows W3C EPUB 3.3 specification
- **W3C Conformance Tested**: 197 integration tests against official EPUB 3.3 test suite
- **Layered Architecture**:
  - **Container Layer** (libzip): ZIP archive handling, mimetype validation
  - **Structure Layer** (pugixml): OPF parsing, manifest, spine
  - **Content Layer** (gumbo-parser): XHTML5 parsing, resource extraction
- **Modern C++20**: RAII, smart pointers, move semantics, `std::optional`, `Result<T>`
- **Memory Safe**: Built-in sanitizer support (AddressSanitizer, UBSan)
- **Well Tested**: Google Test framework with comprehensive test suite

## Dependencies

- **C++20** compatible compiler (GCC 10+, Clang 12+, MSVC 2022+)
- **CMake** 3.16+
- **libzip** 1.9+ (ZIP handling)
- **pugixml** 1.14+ (XML parsing)
- **gumbo-parser** 0.12+ (HTML5 parsing)
- **Google Test** 1.14+ (testing)

## Building

### Quick Start

```bash
# Install dependencies (Ubuntu/Debian)
sudo apt-get install -y cmake build-essential pkg-config
sudo apt-get install -y libzip-dev libpugixml-dev libgumbo-dev libgtest-dev

# Clone and build
git clone <repository-url>
cd epub-parser
mkdir build && cd build
cmake ..
cmake --build . -j$(nproc)

# Run tests
ctest --output-on-failure
```

### Build Options

```bash
cmake .. \
  -DCMAKE_BUILD_TYPE=Release \
  -DEPUB_BUILD_STATIC=ON \
  -DEPUB_BUILD_SHARED=OFF \
  -DEPUB_BUILD_TESTS=ON \
  -DEPUB_BUILD_EXAMPLES=ON \
  -DEPUB_BUILD_LIBRARY_ONLY=OFF \
  -DEPUB_ENABLE_SANITIZERS=ON
```

| Option | Default | Description |
|--------|---------|-------------|
| `EPUB_BUILD_STATIC` | ON | Build static library (.a) |
| `EPUB_BUILD_SHARED` | OFF | Build shared library (.so/.dll) |
| `EPUB_BUILD_TESTS` | ON | Build unit tests |
| `EPUB_BUILD_EXAMPLES` | ON | Build example programs |
| `EPUB_BUILD_LIBRARY_ONLY` | OFF | Build only library (skip tests/examples) |
| `EPUB_ENABLE_SANITIZERS` | ON | Enable AddressSanitizer and UBSan |

### Build Types

```bash
# Default: Static library + tests + examples (full development build)
cmake -B build

# Library only (fast, for integration)
cmake -B build -DEPUB_BUILD_LIBRARY_ONLY=ON

# Static + Shared library
cmake -B build -DEPUB_BUILD_SHARED=ON

# Release build with sanitizers disabled (faster runtime)
cmake -B build -DCMAKE_BUILD_TYPE=Release -DEPUB_ENABLE_SANITIZERS=OFF
```

### Installing

```bash
cmake --install . --prefix /usr/local
```

This installs:
- Headers to `${CMAKE_INSTALL_PREFIX}/include/epub_parser/`
- Library to `${CMAKE_INSTALL_PREFIX}/lib/`
- CMake config to `${CMAKE_INSTALL_PREFIX}/lib/cmake/epub-parser/`

## Usage

### Basic Example

```cpp
#include <epub_parser/epub_document.h>
#include <iostream>

int main() {
    // Create document and parse
    epub::parser::EPUBDocument doc("mybook.epub");
    
    if (auto err = doc.parse(); !err.ok()) {
        std::cerr << "Parse failed: " << err.to_string() << std::endl;
        return 1;
    }
    
    // Access package document
    const auto& pkg = doc.package();
    
    // Get metadata (returns empty string if not found)
    std::cout << "Title: " << pkg.title() << std::endl;
    std::cout << "Language: " << pkg.language() << std::endl;
    std::cout << "Version: " << doc.version() << std::endl;
    
    // Get reading order (spine items)
    for (const auto& item : doc.get_reading_order()) {
        std::cout << "Chapter: " << item.href << std::endl;
    }
    
    return 0;
}
```

### Using the Convenience Function

```cpp
#include <epub_parser/epub_document.h>

// Parse with Result<T> pattern
auto result = epub::parser::parse_epub("mybook.epub");
if (!result) {
    const auto& err = result.error();
    std::cerr << "Error: " << err.to_string() << std::endl;
    return 1;
}

// Work with parsed document
const auto& doc = result.value();
std::cout << "Is EPUB 3: " << (doc.is_epub3() ? "yes" : "no") << std::endl;
```

### Parsing Content Documents

```cpp
#include <epub_parser/epub_document.h>
#include <epub_parser/content/html_parser.h>

auto doc_result = epub::parser::parse_epub("book.epub");
if (!doc_result.has_value()) { /* handle error */ }

const auto& doc = doc_result.value();

// Parse a content document from the manifest
auto html_result = doc.parse_content_document("chapter1.xhtml");
if (html_result.has_value()) {
    const auto& html = html_result.value();
    
    // Extract all links
    for (const auto& link : html->extract_links()) {
        std::cout << "Link: " << link << std::endl;
    }
    
    // Extract images
    for (const auto& img : html->extract_image_sources()) {
        std::cout << "Image: " << img << std::endl;
    }
    
    // Get document title
    if (auto title = html->get_title()) {
        std::cout << "Page title: " << *title << std::endl;
    }
    
    // Get heading hierarchy
    for (const auto& h : html->get_heading_hierarchy()) {
        std::cout << "Heading: " << h << std::endl;
    }
}
```

### Listing All Resources

```cpp
auto doc_result = epub::parser::parse_epub("book.epub");
const auto& doc = doc_result.value();

// Get all manifest items
for (const auto& item : doc.get_all_resources()) {
    std::cout << item << std::endl;
}

// Get navigation document (nav.xhtml)
if (auto toc = doc.get_table_of_contents()) {
    std::cout << "TOC: " << toc->href << std::endl;
}
```

## Integrating into Your CMake Project

### Option 1: FetchContent (No Manual Installation)

```cmake
include(FetchContent)
FetchContent_Declare(
    epub-parser
    GIT_REPOSITORY https://github.com/your-repo/epub-parser.git
    GIT_TAG v1.0.0
)
FetchContent_MakeAvailable(epub-parser)

# Your executable
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE epub-parser-lib)
```

### Option 2: Git Submodule

```bash
git submodule add https://github.com/your-repo/epub-parser.git third_party/epub-parser
```

```cmake
add_subdirectory(third_party/epub-parser)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE epub-parser-lib)
```

### Option 3: Installed Package

```bash
# Install the library
cmake --install build --prefix /usr/local
```

```cmake
find_package(epub-parser REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE EPubParser::epub-parser-lib)
```

### Option 4: Manual Integration (Copy Library)

Build the static library:

```bash
cmake -B build -DEPUB_BUILD_LIBRARY_ONLY=ON -DCMAKE_BUILD_TYPE=Release
cmake --install build --prefix /path/to/your/project/deps
```

Your project's CMakeLists.txt:

```cmake
find_package(epub-parser REQUIRED)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE epub-parser-lib)

# Link order matters - put dependencies after the library
target_link_libraries(my_app PRIVATE
    epub-parser-lib
    zip
    pugixml
    gumbo
    pthread
)
```

### Option 5: Plain Makefile (No CMake)

```bash
# Build library
cmake -B build -DEPUB_BUILD_LIBRARY_ONLY=ON -DCMAKE_BUILD_TYPE=Release
cmake --install build --prefix /usr/local

# Compile your program
g++ -std=c++20 -I/usr/local/include \
    main.cpp \
    -L/usr/local/lib \
    -lepub-parser \
    -lzip -lpugixml -lgumbo -lpthread \
    -o my_app

# Run (may need to set LD_LIBRARY_PATH)
LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH ./my_app
```

## Error Handling

The library uses a `Result<T>` type for explicit error handling:

```cpp
auto result = epub::parser::parse_epub(path);

if (!result) {
    const auto& err = result.error();
    std::cout << "Error code: " << static_cast<int>(err.code) << std::endl;
    std::cout << "Message: " << err.to_string() << std::endl;
    // Log file/line if needed: err.file, err.line
}
```

### Error Codes

| Code | Description |
|------|-------------|
| `InvalidContainer` | Not a valid ZIP or EPUB container |
| `ZipError` | ZIP archive operation failed |
| `MimetypeMismatch` | mimetype file doesn't match "application/epub+zip" |
| `FileNotFound` | File not found in archive |
| `PathTraversalAttempt` | Zip-slip attack detected |
| `XMLParseError` | Invalid XML in OPF |
| `InvalidOPF` | Malformed OPF document |
| `MissingManifest` | OPF missing manifest element |
| `MissingSpine` | OPF missing spine element |
| `HTMLParseError` | Failed to parse XHTML content |

## Project Structure

```
epub-parser/
├── include/epub_parser/     # Public headers
│   ├── epub_document.h       # Main EPUB document class
│   ├── error.h               # Error handling (Result<T>, Error)
│   ├── export.h              # Visibility macros
│   ├── container/            # Container layer (libzip)
│   │   └── zip_archive.h
│   ├── structure/            # Structure layer (pugixml)
│   │   ├── package_document.h
│   │   ├── opf_parser.h
│   │   ├── manifest.h
│   │   └── spine.h
│   └── content/              # Content layer (gumbo-parser)
│       └── html_parser.h
├── src/                     # Implementation
├── tests/                   # Unit tests
│   ├── epub_tests.cpp       # W3C EPUB conformance tests (197 tests)
│   └── data/epub-tests/     # EPUB test files (~198 files)
├── epub-tests/               # W3C EPUB test suite (submodule)
├── examples/                # Example programs
└── cmake/                   # CMake modules
```

## Architecture

The parser uses a layered architecture where each layer depends only on layers below it:

```
┌─────────────────────────────────────────┐
│           EPUBDocument                  │
│  (Main interface, orchestrates layers)  │
└─────────────────────────────────────────┘
                   │
    ┌──────────────┼──────────────┐
    ▼              ▼              ▼
┌────────┐  ┌─────────────┐  ┌──────────┐
│Container│  │  Structure  │  │ Content  │
│ Layer   │  │   Layer     │  │  Layer   │
├─────────┤  ├─────────────┤  ├──────────┤
│ libzip  │  │  pugixml    │  │ gumbo-   │
│ ZIP I/O │  │  OPF/NCX    │  │ parser   │
│ mimetype│  │  manifest   │  │ XHTML5   │
│ validate│  │  spine      │  │ parsing  │
└─────────┘  └─────────────┘  └──────────┘
```

## Code Style

This project follows modern C++ best practices:

- **RAII**: All resources managed by objects
- **Smart Pointers**: No raw `new/delete`
- **Move Semantics**: Efficient ownership transfer
- **const Correctness**: Methods and parameters marked appropriately
- **Explicit Error Handling**: `Result<T>` type instead of exceptions
- **Namespaces**: `epub::parser` namespace

## Sanitizers

The build system supports sanitizers for detecting runtime issues:

```bash
# AddressSanitizer + UndefinedBehaviorSanitizer (default in Debug)
cmake .. -DCMAKE_BUILD_TYPE=Debug -DEPUB_ENABLE_SANITIZERS=ON
cmake --build .
./bin/epub-parser-tests  # Run with sanitizers enabled
```

## Development

### Setting Up Tests

The test suite includes 197 W3C EPUB 3 conformance tests from the official [EPUB 3.3 Test Suite](https://github.com/w3c/epub-tests).

#### 1. Clone the W3C EPUB Test Suite

```bash
# Inside your epub-parser-cpp directory
git submodule update --init --recursive
# Or clone separately:
git clone --recurse-submodules https://github.com/w3c/epub-tests.git epub-tests
```

#### 2. Generate EPUB Test Files

The W3C test suite contains unpacked test directories. Generate packaged EPUBs:

```bash
cd epub-tests/tests

# Generate all EPUB files (creates .epub files from directories)
./generateEpubs.sh

# This creates ~198 EPUB test files in epub-tests/tests/*.epub
```

#### 3. Copy EPUB Files to Test Data Directory

```bash
# Create test data directory if needed
mkdir -p tests/data/epub-tests

# Copy generated EPUB files
cp epub-tests/tests/*.epub tests/data/epub-tests/

# Verify count (should be ~198 files)
ls tests/data/epub-tests/ | wc -l
```

#### 4. Build and Run Tests

```bash
# Configure with tests enabled
cmake -B build -DEPUB_BUILD_TESTS=ON

# Build
cmake --build build -j$(nproc)

# Run all tests
ctest --output-on-failure

# Or run directly
./build/bin/epub-parser-tests

# Run only EPUB integration tests
./build/bin/epub-parser-tests --gtest_filter=EPUBTestsTest.*

# Run a specific test
./build/bin/epub-parser-tests --gtest_filter=EPUBTestsTest.cnt_css_fonts_ot_ParseSucceeds
```

### Running Tests

```bash
cd build
ctest --output-on-failure

# Or run directly
./bin/epub-parser-tests

# Run specific test
./bin/epub-parser-tests --gtest_filter=OPFParserTest.ParsesValidOPF3

# List all available tests
./bin/epub-parser-tests --gtest_list_tests
```

### Code Formatting

```bash
# Format all source files (requires clang-format)
find src include tests -name "*.cpp" -o -name "*.h" | xargs clang-format -i
```

### Static Analysis

```bash
# Run clang-tidy
cmake .. -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
clang-tidy src/**/*.cpp -- -I include
```

## References

- [EPUB 3.3 Specification](https://www.w3.org/TR/epub-33/)
- [libzip Documentation](https://libzip.org/)
- [pugixml Documentation](https://pugixml.org/)
- [gumbo-parser](https://github.com/google/gumbo-parser)
