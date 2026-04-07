<!-- Context: project-intelligence/technical | Priority: critical | Version: 1.1 | Updated: 2026-04-07 -->

# Technical Domain: EPUB 3.3 Parser

**Purpose**: C++ EPUB 3.3 parser following W3C spec with modern C++ practices.  
**Spec**: [EPUB 3.3](https://www.w3.org/TR/epub-33/)

## Quick Reference
**Update Triggers**: Spec changes | New parser features | Build updates  
**Audience**: C++ developers, AI agents

## Primary Stack

| Layer | Technology | Version | Purpose |
|-------|-----------|---------|---------|
| Language | C++ | 20 | Modern features, performance |
| Build | CMake | 3.16+ | Cross-platform builds |
| Testing | Google Test | 1.14+ | Unit testing |
| Container | libzip | 1.9+ | EPUB ZIP handling |
| Structure | pugixml | 1.14+ | OPF/NCX XML parsing |
| Content | gumbo-parser | 0.12+ | XHTML5 parsing |
| Sanitizers | ASan/UBSan | Built-in | Memory safety |

## Architecture

```
EPUB Document
├── Container Layer (libzip) - ZIP access, mimetype
├── Structure Layer (pugixml) - OPF, manifest, spine
└── Content Layer (gumbo-parser) - XHTML5 parsing
```

**Design**: RAII resources, smart pointers, immutable data, `Result<T,E>` errors

## Code Patterns

### Container Layer (libzip)
```cpp
class ZipArchive {
    zip_t* archive_{nullptr};
public:
    explicit ZipArchive(const fs::path& path) {
        int err;
        archive_ = zip_open(path.c_str(), ZIP_RDONLY, &err);
        if (!archive_) throw std::runtime_error("ZIP open failed");
    }
    ~ZipArchive() { if (archive_) zip_close(archive_); }
    ZipArchive(const ZipArchive&) = delete;
    ZipArchive(ZipArchive&& o) noexcept : archive_(o.archive_) { o.archive_ = nullptr; }
    
    std::string readFile(const std::string& name) {
        zip_stat_t st;
        if (zip_stat(archive_, name.c_str(), 0, &st) != 0) return {};
        // ... zip_fopen, read, return
    }
};
```

### Structure Layer (pugixml)
```cpp
Result<Package> parseOPF(const std::string& xml) {
    pugi::xml_document doc;
    auto res = doc.load_string(xml.c_str());
    if (!res) return Error{ErrorCode::XMLParseError, res.description()};
    
    Package pkg;
    auto pkg_node = doc.child("package");
    for (auto& item : pkg_node.child("manifest").children("item")) {
        pkg.manifest.push_back({
            item.attribute("id").as_string(),
            item.attribute("href").as_string(),
            item.attribute("media-type").as_string()
        });
    }
    return pkg;
}
```

### Content Layer (gumbo-parser)
```cpp
class HTMLDocument {
    GumboOutput* out_{nullptr};
public:
    explicit HTMLDocument(const std::string& html) 
        : out_(gumbo_parse(html.c_str())) {}
    ~HTMLDocument() { gumbo_destroy_output(&kGumboDefaultOptions, out_); }
    HTMLDocument(const HTMLDocument&) = delete;
    HTMLDocument(HTMLDocument&& o) noexcept : out_(o.out_) { o.out_ = nullptr; }
    
    std::vector<std::string> extractLinks() const {
        std::vector<std::string> links;
        traverse(out_->root, [&links](GumboNode* n) {
            if (n->type == GUMBO_NODE_ELEMENT && n->v.element.tag == GUMBO_TAG_A) {
                if (auto* href = gumbo_get_attribute(&n->v.element.attributes, "href"))
                    links.push_back(href->value);
            }
        });
        return links;
    }
};
```

## Naming Conventions

| Type | Convention | Example |
|------|-----------|---------|
| Files | snake_case | `epub_parser.cpp` |
| Classes | PascalCase | `ZipArchive` |
| Functions | camelCase | `parseOPF()` |
| Private | trailing_ | `archive_` |
| Constants | kPascalCase | `kMaxPathLength` |
| Namespaces | snake_case | `epub::container` |

## Code Standards

- **C++20** - concepts, ranges, designated initializers
- **No raw pointers** - smart pointers only
- **No exceptions for control flow** - use `Result<T,E>`
- **const correctness**, **explicit**, **override**, **nodiscard**

### CMake
```cmake
set(CMAKE_CXX_FLAGS "-fsanitize=address,undefined -fno-omit-frame-pointer")
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBZIP REQUIRED libzip>=1.9)
find_package(PugiXML REQUIRED)
find_package(Gumbo REQUIRED)
```

### Testing
```cpp
TEST_F(EPUBParserTest, ParsesValidEPUB) {
    auto result = parser_->parse(testDir_ / "valid.epub");
    EXPECT_TRUE(result.has_value());
}
```

## Security

- **ZIP validation** - prevent zip-slip, path traversal
- **XML limits** - pugixml prevents XXE by default
- **Size limits** - max file sizes, entry counts
- **Mimetype check** - validate `application/epub+zip`
- **Sanitizers** - `-fsanitize=address,undefined`
- **RAII wrappers** - all C libraries wrapped

## 📂 Codebase References

**Source**:
- `include/epub_parser/epub_document.h` - Main interface
- `src/container/zip_archive.cpp` - libzip wrapper
- `src/structure/opf_parser.cpp` - pugixml parsing
- `src/content/html_parser.cpp` - gumbo parsing

**Build**:
- `CMakeLists.txt` - Build config
- `cmake/FindGumbo.cmake` - gumbo finder
- `.clang-format` - LLVM style
- `.clang-tidy` - Static analysis

## Reference Libraries

Clone for local reference:
```bash
mkdir -p third_party/reference && cd third_party/reference
git clone https://github.com/nih-at/libzip.git       # Container layer
git clone https://github.com/zeux/pugixml.git        # Structure layer  
git clone https://github.com/google/gumbo-parser.git # Content layer
```

## Related
- EPUB 3.3: https://www.w3.org/TR/epub-33/
- libzip: https://libzip.org/
- pugixml: https://pugixml.org/
- gumbo: https://github.com/google/gumbo-parser
