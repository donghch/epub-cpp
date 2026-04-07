#pragma once

#include <gumbo.h>
#include <string>
#include <vector>
#include <functional>
#include <memory>

#include "epub_parser/export.h"
#include "epub_parser/error.h"

namespace epub {
namespace parser {
namespace content {

// =============================================================================
// HTML Node Type
// =============================================================================
enum class NodeType {
    Document,
    Element,
    Text,
    CDATA,
    Comment,
    Whitespace
};

// =============================================================================
// HTML Document RAII Wrapper
// =============================================================================
// Thread-safe wrapper around gumbo-parser with move semantics
// =============================================================================
class EPUB_PARSER_API HTMLDocument {
public:
    // =============================================================================
    // Constructors / Destructor
    // =============================================================================
    explicit HTMLDocument(const std::string& html);
    ~HTMLDocument();
    
    // Move semantics only
    HTMLDocument(HTMLDocument&& other) noexcept;
    HTMLDocument& operator=(HTMLDocument&& other) noexcept;
    
    HTMLDocument(const HTMLDocument&) = delete;
    HTMLDocument& operator=(const HTMLDocument&) = delete;
    
    // =============================================================================
    // Document Properties
    // =============================================================================
    [[nodiscard]] bool has_root() const noexcept { return output_ != nullptr && output_->root != nullptr; }
    [[nodiscard]] bool in_quirks_mode() const noexcept;
    
    // =============================================================================
    // Link Extraction
    // =============================================================================
    [[nodiscard]] std::vector<std::string> extract_links() const;
    [[nodiscard]] std::vector<std::string> extract_stylesheet_links() const;
    [[nodiscard]] std::vector<std::string> extract_script_sources() const;
    [[nodiscard]] std::vector<std::string> extract_image_sources() const;
    
    // =============================================================================
    // Metadata Extraction
    // =============================================================================
    [[nodiscard]] std::optional<std::string> get_title() const;
    [[nodiscard]] std::optional<std::string> get_language() const;
    [[nodiscard]] std::vector<std::string> get_meta_properties(const std::string& property) const;
    
    // =============================================================================
    // Navigation
    // =============================================================================
    [[nodiscard]] std::vector<std::string> get_heading_hierarchy() const;
    
    // =============================================================================
    // Raw Access (advanced use)
    // =============================================================================
    [[nodiscard]] const GumboOutput* raw_output() const noexcept { return output_; }
    
private:
    GumboOutput* output_{nullptr};
    
    // =============================================================================
    // Internal Helpers
    // =============================================================================
    void traverse_nodes(std::function<void(GumboNode*)> callback) const;
    static void traverse_node_impl(GumboNode* node, const std::function<void(GumboNode*)>& callback);
};

} // namespace content
} // namespace parser
} // namespace epub
