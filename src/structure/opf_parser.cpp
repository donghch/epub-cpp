#include "epub_parser/structure/opf_parser.h"

#include <pugixml.hpp>
#include <fstream>
#include <sstream>

namespace epub {
namespace parser {
namespace structure {

// =============================================================================
// OPFParser Implementation
// =============================================================================

Result<PackageDocument> OPFParser::parse(const std::string& xml_content) {
    pugi::xml_document doc;
    pugi::xml_parse_result parse_result = doc.load_string(xml_content.c_str());
    
    if (!parse_result) {
        return Error{ErrorCode::XMLParseError, 
                     std::string("XML parse error: ") + parse_result.description()};
    }
    
    PackageDocument package;
    
    // Get package element
    pugi::xml_node package_node = doc.child("package");
    if (!package_node) {
        return Error{ErrorCode::InvalidOPF, "Missing <package> root element"};
    }
    
    // Parse version
    pugi::xml_attribute version_attr = package_node.attribute("version");
    if (version_attr) {
        package.set_version(version_attr.as_string());
    }
    
    // Parse unique-identifier
    pugi::xml_attribute uid_attr = package_node.attribute("unique-identifier");
    if (uid_attr) {
        package.set_unique_identifier(uid_attr.as_string());
    }
    
    // Parse metadata
    pugi::xml_node metadata_node = package_node.child("metadata");
    if (metadata_node) {
        parse_metadata(package, metadata_node);
    }
    
    // Parse manifest
    pugi::xml_node manifest_node = package_node.child("manifest");
    if (manifest_node) {
        parse_manifest(package, manifest_node);
    } else {
        return Error{ErrorCode::MissingManifest, "Missing <manifest> element"};
    }
    
    // Parse spine
    pugi::xml_node spine_node = package_node.child("spine");
    if (spine_node) {
        parse_spine(package, spine_node);
    } else {
        return Error{ErrorCode::MissingSpine, "Missing <spine> element"};
    }
    
    return package;
}

Result<PackageDocument> OPFParser::parse_file(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        return Error{ErrorCode::FileNotFound, 
                     "Cannot open OPF file: " + file_path};
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return parse(buffer.str());
}

void OPFParser::parse_metadata(PackageDocument& pkg, const pugi::xml_node& node) {
    // Parse DC metadata elements
    for (pugi::xml_node& child : node.children()) {
        std::string name = child.name();
        
        // DC elements (e.g., dc:title, dc:creator)
        if (name.starts_with("dc:")) {
            MetadataEntry entry;
            entry.property = name.substr(3); // Remove "dc:" prefix
            entry.value = child.text().as_string();
            entry.id = child.attribute("id").as_string();
            entry.lang = child.attribute("xml:lang").as_string();
            
            pkg.add_metadata(std::move(entry));
        }
        // Meta elements (EPUB 3)
        else if (name == "meta") {
            MetadataEntry entry;
            entry.property = child.attribute("property").as_string();
            entry.value = child.text().as_string();
            entry.id = child.attribute("id").as_string();
            
            pkg.add_metadata(std::move(entry));
        }
    }
}

void OPFParser::parse_manifest(PackageDocument& pkg, const pugi::xml_node& node) {
    for (pugi::xml_node& item : node.children("item")) {
        ManifestItem mi;
        mi.id = item.attribute("id").as_string();
        mi.href = item.attribute("href").as_string();
        mi.media_type = item.attribute("media-type").as_string();
        mi.properties = item.attribute("properties").as_string();
        mi.media_overlay = item.attribute("media-overlay").as_string();
        mi.fallback = item.attribute("fallback").as_string();
        
        pkg.add_manifest_item(std::move(mi));
    }
}

void OPFParser::parse_spine(PackageDocument& pkg, const pugi::xml_node& node) {
    // Get TOC reference (EPUB 2 NCX)
    pugi::xml_attribute toc_attr = node.attribute("toc");
    if (toc_attr) {
        pkg.set_toc_id(toc_attr.as_string());
    }
    
    // Parse itemrefs
    for (pugi::xml_node& itemref : node.children("itemref")) {
        SpineItem si;
        si.idref = itemref.attribute("idref").as_string();
        si.linear = itemref.attribute("linear").as_bool(true);
        si.id = itemref.attribute("id").as_string();
        si.properties = itemref.attribute("properties").as_string();
        
        pkg.add_spine_item(std::move(si));
    }
}

} // namespace structure
} // namespace parser
} // namespace epub
