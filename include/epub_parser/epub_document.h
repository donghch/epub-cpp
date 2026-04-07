#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <vector>
#include <optional>

#include "epub_parser/export.h"
#include "epub_parser/error.h"
#include "epub_parser/container/zip_archive.h"
#include "epub_parser/structure/package_document.h"

namespace epub {
namespace parser {

// =============================================================================
// Forward Declarations
// =============================================================================
namespace content {
    class HTMLDocument;
}

// =============================================================================
// EPUB Document
// =============================================================================
// Main entry point for parsing and accessing EPUB 3.3 documents
// =============================================================================
class EPUB_PARSER_API EPUBDocument {
public:
    // =============================================================================
    // Constructors / Destructor
    // =============================================================================
    explicit EPUBDocument(std::filesystem::path path);
    ~EPUBDocument();
    
    // Move semantics only
    EPUBDocument(EPUBDocument&& other) noexcept;
    EPUBDocument& operator=(EPUBDocument&& other) noexcept;
    
    EPUBDocument(const EPUBDocument&) = delete;
    EPUBDocument& operator=(const EPUBDocument&) = delete;
    
    // =============================================================================
    // Parsing
    // =============================================================================
    [[nodiscard]] Error parse();
    [[nodiscard]] bool is_parsed() const noexcept { return parsed_; }
    
    // =============================================================================
    // Document Properties
    // =============================================================================
    [[nodiscard]] const std::filesystem::path& path() const noexcept { return path_; }
    [[nodiscard]] const structure::PackageDocument& package() const noexcept { return package_; }
    [[nodiscard]] std::string version() const;
    [[nodiscard]] bool is_epub3() const noexcept;
    
    // =============================================================================
    // Content Access
    // =============================================================================
    [[nodiscard]] Result<std::string> read_content_file(const std::string& href) const;
    [[nodiscard]] Result<std::unique_ptr<content::HTMLDocument>> parse_content_document(const std::string& href) const;
    
    // =============================================================================
    // Navigation
    // =============================================================================
    [[nodiscard]] std::optional<structure::ManifestItem> get_table_of_contents() const;
    [[nodiscard]] std::vector<structure::ManifestItem> get_reading_order() const;
    [[nodiscard]] std::vector<std::string> get_all_resources() const;
    
private:
    std::filesystem::path path_;
    std::unique_ptr<container::ZipArchive> archive_;
    structure::PackageDocument package_;
    bool parsed_{false};
    
    // Container.xml parsing
    [[nodiscard]] Result<std::string> get_opf_path_from_container() const;
};

// =============================================================================
// Convenience Functions
// =============================================================================
[[nodiscard]] EPUB_PARSER_API Result<EPUBDocument> parse_epub(const std::filesystem::path& path);
[[nodiscard]] EPUB_PARSER_API bool is_valid_epub(const std::filesystem::path& path);

} // namespace parser
} // namespace epub
