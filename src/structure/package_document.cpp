#include "epub_parser/structure/package_document.h"

namespace epub {
namespace parser {
namespace structure {

// =============================================================================
// ManifestItem Implementation
// =============================================================================

bool ManifestItem::is_navigation_document() const noexcept {
    return properties.find("nav") != std::string::npos;
}

bool ManifestItem::is_cover_image() const noexcept {
    return properties.find("cover-image") != std::string::npos;
}

// =============================================================================
// PackageDocument Implementation
// =============================================================================

std::optional<std::string> PackageDocument::get_metadata(const std::string& property) const {
    for (const auto& entry : metadata_) {
        if (entry.property == property) {
            return entry.value;
        }
    }
    return std::nullopt;
}

std::string PackageDocument::title() const {
    auto title_opt = get_metadata("title");
    return title_opt.value_or("");
}

std::string PackageDocument::identifier() const {
    auto id_opt = get_metadata("identifier");
    return id_opt.value_or(unique_identifier_);
}

std::string PackageDocument::language() const {
    auto lang_opt = get_metadata("language");
    return lang_opt.value_or("");
}

std::optional<ManifestItem> PackageDocument::find_manifest_item(const std::string& id) const {
    for (const auto& item : manifest_) {
        if (item.id == id) {
            return item;
        }
    }
    return std::nullopt;
}

std::optional<ManifestItem> PackageDocument::find_manifest_item_by_href(const std::string& href) const {
    for (const auto& item : manifest_) {
        if (item.href == href) {
            return item;
        }
    }
    return std::nullopt;
}

std::vector<ManifestItem> PackageDocument::get_items_by_type(const std::string& media_type) const {
    std::vector<ManifestItem> items;
    for (const auto& item : manifest_) {
        if (item.media_type == media_type) {
            items.push_back(item);
        }
    }
    return items;
}

std::optional<ManifestItem> PackageDocument::get_toc_item() const {
    if (!toc_id_.empty()) {
        return find_manifest_item(toc_id_);
    }
    
    // EPUB 3: Look for nav document
    for (const auto& item : manifest_) {
        if (item.is_navigation_document()) {
            return item;
        }
    }
    
    return std::nullopt;
}

} // namespace structure
} // namespace parser
} // namespace epub
