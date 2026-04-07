#pragma once

#include <string>
#include <cstddef>

#include "epub_parser/export.h"
#include "epub_parser/error.h"
#include "epub_parser/structure/package_document.h"

// Forward declaration for pugixml
namespace pugi {
    class xml_node;
}

namespace epub {
namespace parser {
namespace structure {

// =============================================================================
// OPF Parser
// =============================================================================
// Parses EPUB Package Document (OPF) using pugixml
// =============================================================================
class EPUB_PARSER_API OPFParser {
public:
    // =============================================================================
    // Parse Methods
    // =============================================================================
    [[nodiscard]] static Result<PackageDocument> parse(const std::string& xml_content);
    [[nodiscard]] static Result<PackageDocument> parse_file(const std::string& file_path);
    
private:
    // =============================================================================
    // Internal Parse Helpers
    // =============================================================================
    static void parse_metadata(PackageDocument& pkg, const pugi::xml_node& node);
    static void parse_manifest(PackageDocument& pkg, const pugi::xml_node& node);
    static void parse_spine(PackageDocument& pkg, const pugi::xml_node& node);
};

} // namespace structure
} // namespace parser
} // namespace epub
