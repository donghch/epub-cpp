# EPUB 3.3 Parser

A modern C++20 library for parsing EPUB 3.3 documents following W3C specifications.

## Features

- **EPUB 3.3 Compliant**: Follows W3C EPUB 3.3 specification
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
  -DEPUB_BUILD_TESTS=ON \
  -DEPUB_BUILD_EXAMPLES=ON \
  -DEPUB_ENABLE_SANITIZERS=ON \
  -DEPUB_BUILD_SHARED=OFF
```

| Option | Default | Description |
|--------|---------|-------------|
| `EPUB_BUILD_TESTS` | ON | Build unit tests |
| `EPUB_BUILD_EXAMPLES` | ON | Build example programs |
| `EPUB_ENABLE_SANITIZERS` | ON | Enable AddressSanitizer and UBSan |
| `EPUB_BUILD_SHARED` | OFF | Build shared library instead of static |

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
    // Parse an EPUB file
    auto result = epub::parser::parse_epub("mybook.epub");
    
    if (!result.has_value()) {
        std::cerr << "Error: " << result.error().to_string() << std::endl;
        return 1;
    }
    
    const auto& doc = result.value();
    const auto& pkg = doc.package();
    
    // Access metadata
    std::cout << "Title: " << pkg.title() << std::endl;
    std::cout << "Language: " << pkg.language() << std::endl;
    
    // Get reading order (spine items)
    for (const auto& item : doc.get_reading_order()) {
        std::cout << "Chapter: " << item.href << std::endl;
    }
    
    return 0;
}
```

### Using EPUBDocument Directly

```cpp
#include <epub_parser/epub_document.h>

epub::parser::EPUBDocument doc("mybook.epub");
if (auto err = doc.parse(); !err.ok()) {
    std::cerr << "Parse failed: " << err.to_string() << std::endl;
    return 1;
}

std::cout << "Version: " << doc.version() << std::endl;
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

## Using in Your CMake Project

### As a Subdirectory

```cmake
add_subdirectory(third_party/epub-parser)
target_link_libraries(your_target PRIVATE epub-parser-lib)
```

### As an Installed Package

```cmake
find_package(epub-parser REQUIRED)
target_link_libraries(your_target PRIVATE EPubParser::epub-parser-lib)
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

### Running Tests

```bash
cd build
ctest --output-on-failure

# Or run directly
./bin/epub-parser-tests

# Run specific test
./bin/epub-parser-tests --gtest_filter=OPFParserTest.ParsesValidOPF3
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
