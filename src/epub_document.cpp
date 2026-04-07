#include "epub_parser/epub_document.h"

#include "epub_parser/content/html_parser.h"
#include "epub_parser/structure/opf_parser.h"

#include <pugixml.hpp>

namespace epub {
namespace parser {

// =============================================================================
// EPUBDocument Implementation
// =============================================================================

EPUBDocument::EPUBDocument(std::filesystem::path path) 
    : path_(std::move(path)) {}

EPUBDocument::~EPUBDocument() = default;

EPUBDocument::EPUBDocument(EPUBDocument&& other) noexcept
    : path_(std::move(other.path_))
    , archive_(std::move(other.archive_))
    , package_(std::move(other.package_))
    , parsed_(other.parsed_) {
    other.parsed_ = false;
}

EPUBDocument& EPUBDocument::operator=(EPUBDocument&& other) noexcept {
    if (this != &other) {
        path_ = std::move(other.path_);
        archive_ = std::move(other.archive_);
        package_ = std::move(other.package_);
        parsed_ = other.parsed_;
        other.parsed_ = false;
    }
    return *this;
}

Error EPUBDocument::parse() {
    if (parsed_) {
        return Error{ErrorCode::Success, ""};
    }
    
    // Open ZIP archive
    try {
        archive_ = std::make_unique<container::ZipArchive>(path_);
    } catch (const std::exception& e) {
        return Error{ErrorCode::InvalidContainer, e.what()};
    }
    
    // Validate mimetype
    auto mimetype_result = archive_->read_mimetype();
    if (!mimetype_result.has_value()) {
        return mimetype_result.error();
    }
    
    const std::string& mimetype = mimetype_result.value();
    if (mimetype.find("application/epub+zip") == std::string::npos) {
        return Error{ErrorCode::MimetypeMismatch, 
                     "Invalid mimetype: " + mimetype};
    }
    
    // Get OPF path from container.xml
    auto opf_path_result = get_opf_path_from_container();
    if (!opf_path_result.has_value()) {
        return opf_path_result.error();
    }
    std::string opf_path = std::move(opf_path_result.value());
    
    // Read OPF file
    auto opf_content_result = archive_->read_file(opf_path);
    if (!opf_content_result.has_value()) {
        return opf_content_result.error();
    }
    
    // Parse OPF
    auto package_result = structure::OPFParser::parse(opf_content_result.value());
    if (!package_result.has_value()) {
        return package_result.error();
    }
    
    package_ = std::move(package_result.value());
    parsed_ = true;
    
    return Error{ErrorCode::Success, ""};
}

std::string EPUBDocument::version() const {
    return package_.version();
}

bool EPUBDocument::is_epub3() const noexcept {
    return package_.is_epub3();
}

Result<std::string> EPUBDocument::read_content_file(const std::string& href) const {
    if (!parsed_ || !archive_) {
        return Error{ErrorCode::InvalidContainer, "Document not parsed"};
    }
    
    // Find the item in manifest to verify it exists
    auto item = package_.find_manifest_item_by_href(href);
    if (!item.has_value()) {
        return Error{ErrorCode::ResourceNotFound, 
                     "Resource not in manifest: " + href};
    }
    
    return archive_->read_file(href);
}

Result<std::unique_ptr<content::HTMLDocument>> EPUBDocument::parse_content_document(
    const std::string& href) const {
    
    auto content_result = read_content_file(href);
    if (!content_result.has_value()) {
        return content_result.error();
    }
    
    try {
        auto doc = std::make_unique<content::HTMLDocument>(content_result.value());
        return doc;
    } catch (const std::exception& e) {
        return Error{ErrorCode::HTMLParseError, e.what()};
    }
}

std::optional<structure::ManifestItem> EPUBDocument::get_table_of_contents() const {
    return package_.get_toc_item();
}

std::vector<structure::ManifestItem> EPUBDocument::get_reading_order() const {
    std::vector<structure::ManifestItem> reading_order;
    
    for (const auto& spine_item : package_.spine()) {
        if (spine_item.linear) {
            auto manifest_item = package_.find_manifest_item(spine_item.idref);
            if (manifest_item.has_value()) {
                reading_order.push_back(manifest_item.value());
            }
        }
    }
    
    return reading_order;
}

std::vector<std::string> EPUBDocument::get_all_resources() const {
    std::vector<std::string> resources;
    for (const auto& item : package_.manifest()) {
        resources.push_back(item.href);
    }
    return resources;
}

Result<std::string> EPUBDocument::get_opf_path_from_container() const {
    auto container_result = archive_->read_container_xml();
    if (!container_result.has_value()) {
        return container_result.error();
    }
    
    pugi::xml_document doc;
    pugi::xml_parse_result parse_result = doc.load_string(container_result.value().c_str());
    
    if (!parse_result) {
        return Error{ErrorCode::XMLParseError, 
                     "Failed to parse container.xml"};
    }
    
    pugi::xml_node rootfile = doc.child("container")
                                   .child("rootfiles")
                                   .child("rootfile");
    
    if (!rootfile) {
        return Error{ErrorCode::InvalidContainer, 
                     "Missing rootfile in container.xml"};
    }
    
    pugi::xml_attribute path_attr = rootfile.attribute("full-path");
    if (!path_attr) {
        return Error{ErrorCode::InvalidContainer, 
                     "Missing full-path attribute in rootfile"};
    }
    
    return std::string(path_attr.as_string());
}

// =============================================================================
// Convenience Functions
// =============================================================================

Result<EPUBDocument> parse_epub(const std::filesystem::path& path) {
    EPUBDocument doc(path);
    Error result = doc.parse();
    
    if (!result.ok()) {
        return result;
    }
    
    return doc;
}

bool is_valid_epub(const std::filesystem::path& path) {
    auto result = parse_epub(path);
    return result.has_value();
}

} // namespace parser
} // namespace epub
