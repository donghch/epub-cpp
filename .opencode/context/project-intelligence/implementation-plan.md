<!-- Context: project-intelligence/implementation-plan | Priority: critical | Version: 1.0 | Updated: 2026-04-07 -->

# EPUB 3.3 Parser Implementation Plan

**Purpose**: Multi-agent workflow for implementing EPUB 3.3 compliant parser  
**Architecture**: Layered (Container → Structure → Content → Facade)  
**Approach**: Parallel development with well-defined interfaces

---

## Executive Summary

This plan breaks the EPUB parser implementation into **7 sequential phases** with **parallelizable work within each phase**. The architecture follows a strict layering model where each layer depends only on layers below it, enabling concurrent development by multiple agents.

**Key Principle**: Define interfaces first, implement in parallel, integrate at phase boundaries.

---

## Architecture Overview

```
┌─────────────────────────────────────────────────────────────┐
│                    PHASE 7: Integration                      │
│              System tests, examples, polish                  │
└─────────────────────────────────────────────────────────────┘
                               │
┌─────────────────────────────────────────────────────────────┐
│                    PHASE 6: Facade Layer                     │
│  EPUBDocument orchestrates Container→Structure→Content       │
│  - File: epub_document.h/cpp                                 │
│  - Depends on: All lower layers                              │
└─────────────────────────────────────────────────────────────┘
                               │
┌─────────────────────────────────────────────────────────────┐
│                    PHASE 5: Content Layer                    │
│  HTML5/XHTML parsing with gumbo-parser                       │
│  - File: html_parser.h/cpp                                   │
│  - Depends on: Error system                                  │
└─────────────────────────────────────────────────────────────┘
                               │
┌─────────────────────────────────────────────────────────────┐
│                   PHASE 4: Structure Layer                   │
│  OPF parsing, Package Document, Manifest, Spine             │
│  - Files: opf_parser.h/cpp, package_document.h/cpp          │
│  - Depends on: Error system, XML parsing (pugixml)          │
└─────────────────────────────────────────────────────────────┘
                               │
┌─────────────────────────────────────────────────────────────┐
│                   PHASE 3: Container Layer                   │
│  ZIP handling, mimetype validation, container.xml           │
│  - File: zip_archive.h/cpp                                  │
│  - Depends on: Error system, libzip                         │
└─────────────────────────────────────────────────────────────┘
                               │
┌─────────────────────────────────────────────────────────────┐
│                   PHASE 2: Error System                      │
│  ErrorCode, Error, Result<T>, error_category                │
│  - File: error.h/cpp                                        │
│  - Depends on: Standard library only                        │
└─────────────────────────────────────────────────────────────┘
                               │
┌─────────────────────────────────────────────────────────────┐
│                   PHASE 1: Foundation                        │
│  Export macros, build system, dependencies                  │
│  - Files: export.h, CMakeLists.txt, cmake/*.cmake           │
│  - Depends on: Nothing (bootstrap)                          │
└─────────────────────────────────────────────────────────────┘
```

---

## Interface Contracts

### Between Layers

**Container → Structure Interface**:
```cpp
// Container provides:
Result<std::string> ZipArchive::read_file(const std::string& name);
Result<std::string> ZipArchive::read_mimetype();
Result<std::string> ZipArchive::read_container_xml();

// Structure consumes:
std::string container_xml = archive.read_container_xml().value();
Result<PackageDocument> OPFParser::parse(const std::string& xml_content);
```

**Structure → Content Interface**:
```cpp
// Structure provides:
struct ManifestItem {
    std::string id, href, media_type, properties;
};
std::vector<ManifestItem> PackageDocument::get_items_by_type("application/xhtml+xml");

// Content consumes:
auto item = pkg.find_manifest_item_by_href("chapter1.xhtml");
HTMLDocument doc(html_content);
```

**Facade → All Layers Interface**:
```cpp
// High-level API:
Result<EPUBDocument> parse_epub(const std::filesystem::path& path);
EPUBDocument::parse() -> orchestrates all layers
EPUBDocument::get_reading_order() -> uses Structure layer
EPUBDocument::parse_content_document() -> uses Content layer
```

---

## Implementation Phases

### PHASE 1: Foundation (Days 1-2)

**Goal**: Establish build system and core macros
**Parallel Tasks**: 3 agents can work simultaneously

**Agent A - Build System**:
- [ ] Root CMakeLists.txt with C++20, options, dependencies
- [ ] Find modules: FindLibZip.cmake, FindPugiXML.cmake, FindGumbo.cmake
- [ ] CompilerOptions.cmake with sanitizers
- [ ] Install/package configuration
**Deliverable**: Working build system that finds all dependencies

**Agent B - Core Headers**:
- [ ] export.h with visibility macros (EPUB_PARSER_API)
- [ ] Document naming conventions in code
- [ ] Create header structure (include/epub_parser/)
**Deliverable**: Header skeleton with all class declarations (no implementation)

**Agent C - Test Infrastructure**:
- [ ] tests/CMakeLists.txt with gtest
- [ ] test_main.cpp
- [ ] Test directory structure
- [ ] Mock test data structure
**Deliverable**: Test runner that compiles and runs empty tests

**Integration Checkpoint**: All agents merge → Verify build system compiles headers

---

### PHASE 2: Error System (Days 3-4)

**Goal**: Implement error handling foundation
**Parallel Tasks**: 2 agents

**Agent A - Error Definitions**:
- [ ] ErrorCode enum with all error categories
- [ ] Error struct with code, message, file, line
- [ ] epub_error_category() singleton
- [ ] std::error_code integration
**Deliverable**: Can create and compare Error objects

**Agent B - Result<T> Template**:
- [ ] Result<T> class with value() and error() accessors
- [ ] Move semantics for Result<T>
- [ ] EPUB_RETURN_IF_ERROR macro
- [ ] Helper functions: make_error_code(), etc.
**Deliverable**: Can use Result<T> in function signatures

**Integration Checkpoint**: Test error handling with sample functions

---

### PHASE 3: Container Layer (Days 5-8)

**Goal**: Implement ZIP archive handling
**Parallel Tasks**: 3 agents

**Agent A - Core ZipArchive**:
- [ ] ZipArchive RAII wrapper for libzip
- [ ] Constructor with path validation
- [ ] Move semantics implementation
- [ ] Destructor with cleanup
**Deliverable**: Can open/close ZIP files

**Agent B - File Operations**:
- [ ] read_file() with buffer management
- [ ] read_file_bytes() for binary content
- [ ] list_files() for archive contents
- [ ] contains() for existence check
**Deliverable**: Can extract files from ZIP

**Agent C - Security & EPUB-Specific**:
- [ ] is_valid_path() - zip-slip prevention
- [ ] Path traversal detection
- [ ] read_mimetype() - EPUB mimetype validation
- [ ] read_container_xml() - META-INF access
- [ ] is_epub_file() helper
**Deliverable**: Secure ZIP reading with EPUB validation

**Integration Checkpoint**: All ZIP operations work together, tests pass

**Key Interface Commitment**:
```cpp
class ZipArchive {
public:
    explicit ZipArchive(const std::filesystem::path& path);
    ~ZipArchive();
    ZipArchive(ZipArchive&&) noexcept;
    
    [[nodiscard]] Result<std::string> read_file(const std::string& name) const;
    [[nodiscard]] Result<std::string> read_mimetype() const;
    [[nodiscard]] Result<std::string> read_container_xml() const;
};
```

---

### PHASE 4: Structure Layer (Days 9-14)

**Goal**: Parse OPF and create Package Document model
**Parallel Tasks**: 4 agents

**Agent A - Data Structures**:
- [ ] ManifestItem struct with properties detection
- [ ] SpineItem struct with linear flag
- [ ] MetadataEntry struct
- [ ] PackageDocument class (data members only)
**Deliverable**: Can construct PackageDocument programmatically

**Agent B - OPF Parser Core**:
- [ ] OPFParser::parse() using pugixml
- [ ] Parse package attributes (version, unique-identifier)
- [ ] Error handling for malformed XML
- [ ] Namespace handling (DC, OPF)
**Deliverable**: Can parse basic OPF XML

**Agent C - Metadata Parsing**:
- [ ] Parse DC metadata (title, creator, identifier, language)
- [ ] Parse EPUB 3 meta properties
- [ ] Handle refinements
- [ ] get_metadata() accessor
**Deliverable**: Metadata extraction works

**Agent D - Manifest & Spine**:
- [ ] Parse manifest items (id, href, media-type, properties)
- [ ] Parse spine itemrefs (idref, linear)
- [ ] TOC reference detection
- [ ] Navigation document detection
**Deliverable**: Full OPF parsing

**Integration Checkpoint**: Can parse real EPUB OPF files

**Key Interface Commitment**:
```cpp
struct ManifestItem {
    std::string id, href, media_type, properties;
    [[nodiscard]] bool is_navigation_document() const;
    [[nodiscard]] bool is_cover_image() const;
};

class PackageDocument {
public:
    [[nodiscard]] std::string title() const;
    [[nodiscard]] std::optional<ManifestItem> find_manifest_item(const std::string& id) const;
    [[nodiscard]] std::optional<ManifestItem> get_toc_item() const;
    // ... other accessors
};
```

---

### PHASE 5: Content Layer (Days 12-16)

**Goal**: Parse XHTML5 content with gumbo-parser
**Parallel Tasks**: 3 agents
**Note**: Can start after Phase 2 completes

**Agent A - HTMLDocument Core**:
- [ ] HTMLDocument RAII wrapper for gumbo
- [ ] Constructor/destructor with memory management
- [ ] Move semantics
- [ ] has_root(), in_quirks_mode() checks
**Deliverable**: Can parse HTML strings

**Agent B - Link Extraction**:
- [ ] extract_links() - <a href="...">
- [ ] extract_stylesheet_links() - <link rel="stylesheet">
- [ ] extract_script_sources() - <script src="...">
- [ ] extract_image_sources() - <img src="...">
**Deliverable**: Can find all linked resources

**Agent C - Metadata & Navigation**:
- [ ] get_title() from <title>
- [ ] get_language() from <html lang="...">
- [ ] get_meta_properties() for EPUB metadata
- [ ] get_heading_hierarchy() for document outline
**Deliverable**: Content analysis works

**Integration Checkpoint**: Can parse XHTML from EPUBs

**Key Interface Commitment**:
```cpp
class HTMLDocument {
public:
    explicit HTMLDocument(const std::string& html);
    ~HTMLDocument();
    HTMLDocument(HTMLDocument&&) noexcept;
    
    [[nodiscard]] std::vector<std::string> extract_links() const;
    [[nodiscard]] std::optional<std::string> get_title() const;
    // ... other methods
};
```

---

### PHASE 6: Facade Layer (Days 15-18)

**Goal**: Orchestrate all layers into cohesive API
**Parallel Tasks**: 2 agents
**Note**: Must wait for Phases 3, 4, 5 to complete

**Agent A - EPUBDocument Core**:
- [ ] EPUBDocument constructor with path
- [ ] parse() method orchestrating layers:
  1. Open ZIP (Container)
  2. Validate mimetype (Container)
  3. Read container.xml (Container)
  4. Find OPF path (Structure)
  5. Read and parse OPF (Structure)
- [ ] Move semantics
**Deliverable**: Can parse complete EPUB

**Agent B - High-Level API**:
- [ ] get_reading_order() using spine
- [ ] get_table_of_contents() using manifest
- [ ] parse_content_document() using Content layer
- [ ] get_all_resources() listing
- [ ] Convenience functions: parse_epub(), is_valid_epub()
**Deliverable**: Complete public API

**Integration Checkpoint**: End-to-end EPUB parsing works

**Key Interface Commitment**:
```cpp
class EPUBDocument {
public:
    explicit EPUBDocument(std::filesystem::path path);
    [[nodiscard]] Error parse();
    
    [[nodiscard]] std::vector<ManifestItem> get_reading_order() const;
    [[nodiscard]] Result<std::unique_ptr<HTMLDocument>> 
        parse_content_document(const std::string& href) const;
};

[[nodiscard]] Result<EPUBDocument> parse_epub(const std::filesystem::path& path);
```

---

### PHASE 7: Integration & Polish (Days 17-21)

**Goal**: System tests, examples, documentation
**Parallel Tasks**: 4 agents

**Agent A - System Tests**:
- [ ] Create test EPUB files (minimal valid EPUB 3)
- [ ] End-to-end parsing tests
- [ ] Error condition tests
- [ ] Performance tests
**Deliverable**: Comprehensive test coverage

**Agent B - Examples**:
- [ ] simple_parse.cpp example
- [ ] extract_metadata example
- [ ] list_contents example
- [ ] Advanced: full-text search example
**Deliverable**: Working examples demonstrating API

**Agent C - Documentation**:
- [ ] API documentation (doxygen)
- [ ] Usage examples in README
- [ ] Architecture documentation
- [ ] Contributing guide
**Deliverable**: Complete documentation

**Agent D - Quality Assurance**:
- [ ] Run clang-tidy on all code
- [ ] Apply clang-format
- [ ] Sanitizer testing (ASan, UBSan, TSan)
- [ ] Memory leak detection
**Deliverable**: Clean static analysis

**Final Integration**: All tests pass, examples work, docs complete

---

## Agent Assignment Strategy

### Skills Required per Agent

**Agent Type A - Infrastructure**: CMake, build systems, CI/CD  
**Agent Type B - Core Implementation**: C++20, RAII, templates  
**Agent Type C - Parser Specialist**: XML, HTML parsing experience  
**Agent Type D - Testing**: gtest, test design, mocking  

### Recommended Team Composition

**4-Agent Team**:
- Agent 1 (Type A+B): Foundation, Error System, Build
- Agent 2 (Type B+C): Container Layer, Facade
- Agent 3 (Type C): Structure Layer (OPF)
- Agent 4 (Type C+D): Content Layer, Testing

**6-Agent Team**:
- Agent 1 (Type A): Build system, dependencies
- Agent 2 (Type B): Error system, utilities
- Agent 3 (Type B+C): Container layer
- Agent 4 (Type C): Structure layer
- Agent 5 (Type C): Content layer
- Agent 6 (Type D): Testing, integration

---

## Communication Protocol

### Daily Standup Format
Each agent reports:
1. What interface contract I'm implementing today
2. What I need from other agents
3. Blockers (if any)

### Interface Change Protocol
If an interface must change:
1. Propose change in shared document
2. Notify all agents using that interface
3. Wait for acknowledgment before implementing
4. Update interface documentation

### Code Review Requirements
- All code must be reviewed before merge
- Reviewers check: Interface compliance, error handling, RAII, tests
- No direct commits to main branch

---

## Dependency Graph

```
Phase 7 (Integration)
         │
         ├── requires: Phase 6
         │
Phase 6 (Facade)
         │
         ├── requires: Phase 3, 4, 5
         │
Phase 5 (Content)       Phase 4 (Structure)       Phase 3 (Container)
         │                       │                         │
         ├── requires: ──────────┼─────────────────────────┤
         │                       │                         │
         │                       ├── requires: Phase 2 ────┤
         │                       │                         │
         │                       │                         │
         └───────────────────────┴─────────────────────────┘
                                 │
                         Phase 2 (Error System)
                                 │
                                 ├── requires: Phase 1
                                 │
                         Phase 1 (Foundation)
```

**Critical Path**: 1 → 2 → (3 || 4 || 5) → 6 → 7

---

## Testing Strategy

### Unit Tests per Layer

**Container Layer Tests**:
- Open valid ZIP file
- Open non-existent file (error)
- Read file contents
- List all files
- Zip-slip attack prevention
- Mimetype validation

**Structure Layer Tests**:
- Parse valid OPF 3.0
- Parse valid OPF 2.0
- Parse OPF without manifest (error)
- Parse OPF without spine (error)
- Extract metadata
- Find manifest items
- Detect navigation document

**Content Layer Tests**:
- Parse valid XHTML5
- Parse malformed HTML (should not crash)
- Extract all links
- Extract stylesheets
- Extract images
- Get title
- Get headings hierarchy

**Facade Tests**:
- Parse valid EPUB 3
- Parse valid EPUB 2
- Parse invalid file (error)
- Get reading order
- Parse content documents

### Integration Tests

- Full EPUB parsing from file
- Large EPUB handling (performance)
- EPUB with many files
- EPUB with encryption (error handling)
- Corrupted ZIP handling

### Test Data

Create test EPUBs in tests/data/:
- `minimal_epub3.epub` - Bare minimum valid EPUB 3
- `minimal_epub2.epub` - Bare minimum valid EPUB 2
- `with_toc.epub` - With navigation document
- `with_media.epub` - With images, audio, video
- `encrypted.epub` - With DRM (should fail gracefully)
- `corrupted.zip` - Invalid ZIP format

---

## Risk Mitigation

### Technical Risks

**Risk: Library dependency not available**
- Mitigation: Provide fallback implementations or clear install instructions
- Contingency: Use header-only alternatives (e.g., miniz instead of libzip)

**Risk: C library memory management bugs**
- Mitigation: Extensive RAII wrapper testing, valgrind/ASan
- Contingency: Replace library if unstable

**Risk: Performance issues with large EPUBs**
- Mitigation: Streaming parsing, lazy loading
- Contingency: Add caching layer

### Schedule Risks

**Risk: Phase takes longer than estimated**
- Mitigation: Weekly checkpoints, early escalation
- Contingency: Reduce scope (e.g., skip EPUB 2 support initially)

**Risk: Interface changes cause cascading rework**
- Mitigation: Freeze interfaces after Phase 2
- Contingency: Version interfaces, maintain backward compatibility

---

## Success Criteria

### Technical Success
- [ ] All 7 phases complete
- [ ] 90%+ test coverage
- [ ] Zero sanitizer errors
- [ ] clang-tidy clean
- [ ] Can parse 10 real EPUBs from Project Gutenberg

### API Success
- [ ] Simple API: parse in 3 lines of code
- [ ] Complete API: access all EPUB features
- [ ] Error handling: meaningful error messages
- [ ] Performance: parse 10MB EPUB in <1 second

### Documentation Success
- [ ] API documentation complete
- [ ] README with quick start
- [ ] Examples for common use cases
- [ ] Architecture guide for contributors

---

## Timeline Summary

| Phase | Duration | Agents | Dependencies |
|-------|----------|--------|--------------|
| 1. Foundation | 2 days | 3 | None |
| 2. Error System | 2 days | 2 | Phase 1 |
| 3. Container | 4 days | 3 | Phase 2 |
| 4. Structure | 6 days | 4 | Phase 2 |
| 5. Content | 5 days | 3 | Phase 2 |
| 6. Facade | 4 days | 2 | Phases 3,4,5 |
| 7. Integration | 5 days | 4 | Phase 6 |
| **Total** | **28 days** | **4-6 agents** | Sequential phases |

**Critical Path Duration**: ~28 days with 4 agents
**With 6 agents**: ~21 days (more parallelism in Phases 3,4,5)

---

## Quick Reference for Agents

### When Starting Work
1. Read this plan
2. Read interface contracts for your layer
3. Check dependent layers are complete
4. Set up feature branch
5. Implement with tests

### Before Submitting
1. All tests pass
2. clang-format applied
3. clang-tidy clean
4. Interface contract satisfied
5. Code reviewed

### Communication Channels
- Daily standup: Interface status
- #container-layer, #structure-layer, #content-layer: Layer-specific
- #general: Cross-cutting concerns

---

## Related Files

- `technical-domain.md` - Tech stack and patterns
- `business-domain.md` - Project purpose and requirements
- `src/` - Implementation directory
- `tests/` - Test directory
- `examples/` - Example programs

---

**Plan Version**: 1.0  
**Last Updated**: 2026-04-07  
**Next Review**: After Phase 2 completion
