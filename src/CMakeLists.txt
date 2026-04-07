add_library(epub-parser-src INTERFACE)

target_sources(epub-parser-src INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/error.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/epub_document.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/container/zip_archive.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/structure/package_document.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/structure/opf_parser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/content/html_parser.cpp
)
