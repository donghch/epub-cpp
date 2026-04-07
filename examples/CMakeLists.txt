# Examples

if(EPUB_BUILD_EXAMPLES)
    add_executable(simple_parse simple_parse.cpp)
    target_link_libraries(simple_parse PRIVATE epub-parser-lib)
    epub_parser_set_warnings(simple_parse)
    epub_parser_enable_sanitizers(simple_parse)
endif()
