#pragma once

#include <zip.h>
#include <filesystem>
#include <string>
#include <vector>
#include <memory>

#include "epub_parser/export.h"
#include "epub_parser/error.h"

namespace epub {
namespace parser {
namespace container {

// =============================================================================
// Zip Archive RAII Wrapper
// =============================================================================
// Thread-safe wrapper around libzip with move semantics
// =============================================================================
class EPUB_PARSER_API ZipArchive {
public:
    // =============================================================================
    // Constructors / Destructor
    // =============================================================================
    explicit ZipArchive(const std::filesystem::path& path);
    ~ZipArchive();
    
    // Move semantics only (not copyable)
    ZipArchive(ZipArchive&& other) noexcept;
    ZipArchive& operator=(ZipArchive&& other) noexcept;
    
    ZipArchive(const ZipArchive&) = delete;
    ZipArchive& operator=(const ZipArchive&) = delete;
    
    // =============================================================================
    // Archive Properties
    // =============================================================================
    [[nodiscard]] bool is_open() const noexcept { return archive_ != nullptr; }
    [[nodiscard]] std::size_t entry_count() const;
    [[nodiscard]] const std::filesystem::path& path() const noexcept { return path_; }
    
    // =============================================================================
    // File Operations
    // =============================================================================
    [[nodiscard]] bool contains(const std::string& name) const;
    [[nodiscard]] Result<std::string> read_file(const std::string& name) const;
    [[nodiscard]] Result<std::vector<std::byte>> read_file_bytes(const std::string& name) const;
    [[nodiscard]] std::vector<std::string> list_files() const;
    
    // =============================================================================
    // EPUB-Specific Operations
    // =============================================================================
    [[nodiscard]] Result<std::string> read_mimetype() const;
    [[nodiscard]] Result<std::string> read_container_xml() const;
    
    // =============================================================================
    // Security Helpers (public for testing)
    // =============================================================================
    // Validate path to prevent zip-slip attacks
    [[nodiscard]] static bool is_valid_path(const std::string& path) noexcept;

private:
    zip_t* archive_{nullptr};
    std::filesystem::path path_;
};

// =============================================================================
// Helper Functions
// =============================================================================
[[nodiscard]] bool is_epub_file(const std::filesystem::path& path);

} // namespace container
} // namespace parser
} // namespace epub
