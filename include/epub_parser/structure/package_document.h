#pragma once

#include <string>
#include <vector>
#include <map>
#include <optional>

#include "epub_parser/export.h"
#include "epub_parser/error.h"

namespace epub {
namespace parser {
namespace structure {

// =============================================================================
// Manifest Item
// =============================================================================
struct EPUB_PARSER_API ManifestItem {
    std::string id;
    std::string href;
    std::string media_type;
    std::string properties;
    std::string media_overlay;
    std::string fallback;
    
    [[nodiscard]] bool is_navigation_document() const noexcept;
    [[nodiscard]] bool is_cover_image() const noexcept;
};

// =============================================================================
// Spine Item Reference
// =============================================================================
struct EPUB_PARSER_API SpineItem {
    std::string idref;
    bool linear{true};
    std::string id;
    std::string properties;
};

// =============================================================================
// Metadata Entry
// =============================================================================
struct EPUB_PARSER_API MetadataEntry {
    std::string property;
    std::string value;
    std::string lang;
    std::string id;
    std::map<std::string, std::string> refinements;
};

// =============================================================================
// Package Document (OPF)
// =============================================================================
class EPUB_PARSER_API PackageDocument {
public:
    // =============================================================================
    // Constructors
    // =============================================================================
    PackageDocument() = default;
    
    // =============================================================================
    // Metadata Access
    // =============================================================================
    [[nodiscard]] const std::vector<MetadataEntry>& metadata() const noexcept { return metadata_; }
    [[nodiscard]] std::optional<std::string> get_metadata(const std::string& property) const;
    [[nodiscard]] std::string title() const;
    [[nodiscard]] std::string identifier() const;
    [[nodiscard]] std::string language() const;
    
    // =============================================================================
    // Manifest Access
    // =============================================================================
    [[nodiscard]] const std::vector<ManifestItem>& manifest() const noexcept { return manifest_; }
    [[nodiscard]] std::optional<ManifestItem> find_manifest_item(const std::string& id) const;
    [[nodiscard]] std::optional<ManifestItem> find_manifest_item_by_href(const std::string& href) const;
    [[nodiscard]] std::vector<ManifestItem> get_items_by_type(const std::string& media_type) const;
    
    // =============================================================================
    // Spine Access
    // =============================================================================
    [[nodiscard]] const std::vector<SpineItem>& spine() const noexcept { return spine_; }
    [[nodiscard]] bool spine_has_toc() const noexcept { return !toc_id_.empty(); }
    [[nodiscard]] std::optional<ManifestItem> get_toc_item() const;
    
    // =============================================================================
    // EPUB Version
    // =============================================================================
    [[nodiscard]] const std::string& version() const noexcept { return version_; }
    [[nodiscard]] bool is_epub3() const noexcept { return version_.starts_with("3."); }
    
    // =============================================================================
    // Internal Setters (used by parser)
    // =============================================================================
    void add_metadata(MetadataEntry entry) { metadata_.push_back(std::move(entry)); }
    void add_manifest_item(ManifestItem item) { manifest_.push_back(std::move(item)); }
    void add_spine_item(SpineItem item) { spine_.push_back(std::move(item)); }
    void set_version(std::string version) { version_ = std::move(version); }
    void set_toc_id(std::string id) { toc_id_ = std::move(id); }
    void set_unique_identifier(std::string id) { unique_identifier_ = std::move(id); }
    
private:
    std::vector<MetadataEntry> metadata_;
    std::vector<ManifestItem> manifest_;
    std::vector<SpineItem> spine_;
    std::string version_;
    std::string toc_id_;
    std::string unique_identifier_;
};

} // namespace structure
} // namespace parser
} // namespace epub
