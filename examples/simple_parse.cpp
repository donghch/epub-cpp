#include <epub_parser/epub_document.h>
#include <iostream>
#include <cstdlib>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <epub-file>" << std::endl;
        return 1;
    }

    std::filesystem::path epub_path(argv[1]);
    
    std::cout << "Parsing EPUB: " << epub_path << std::endl;
    
    // Parse the EPUB
    auto result = epub::parser::parse_epub(epub_path);
    
    if (!result.has_value()) {
        std::cerr << "Error: " << result.error().to_string() << std::endl;
        return 1;
    }
    
    const auto& doc = result.value();
    const auto& pkg = doc.package();
    
    // Print basic info
    std::cout << "\n=== EPUB Info ===" << std::endl;
    std::cout << "Version: " << doc.version() << std::endl;
    std::cout << "Title: " << pkg.title() << std::endl;
    std::cout << "Language: " << pkg.language() << std::endl;
    std::cout << "Identifier: " << pkg.identifier() << std::endl;
    
    // Print manifest info
    std::cout << "\n=== Manifest ===" << std::endl;
    std::cout << "Total items: " << pkg.manifest().size() << std::endl;
    
    for (const auto& item : pkg.manifest()) {
        std::cout << "  - " << item.id << ": " << item.href 
                  << " (" << item.media_type << ")" << std::endl;
    }
    
    // Print spine/reading order
    std::cout << "\n=== Reading Order ===" << std::endl;
    auto reading_order = doc.get_reading_order();
    std::cout << "Linear items: " << reading_order.size() << std::endl;
    
    for (const auto& item : reading_order) {
        std::cout << "  - " << item.href << std::endl;
    }
    
    // Get table of contents
    std::cout << "\n=== Navigation ===" << std::endl;
    auto toc = doc.get_table_of_contents();
    if (toc.has_value()) {
        std::cout << "TOC: " << toc.value().href << std::endl;
    } else {
        std::cout << "No TOC found" << std::endl;
    }
    
    std::cout << "\nParse successful!" << std::endl;
    return 0;
}
