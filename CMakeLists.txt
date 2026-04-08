cmake_minimum_required(VERSION 3.16)
project(epub-parser VERSION 1.0.0 LANGUAGES CXX)

# =============================================================================
# C++ Standard Configuration
# =============================================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =============================================================================
# Output Directories
# =============================================================================
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# =============================================================================
# CMake Modules Path
# =============================================================================
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

# =============================================================================
# Build Options
# =============================================================================
option(EPUB_BUILD_STATIC "Build static library (.a)" ON)
option(EPUB_BUILD_SHARED "Build shared library (.so/.dll)" OFF)
option(EPUB_BUILD_TESTS "Build unit tests" ON)
option(EPUB_ENABLE_SANITIZERS "Enable address/undefined behavior sanitizers" ON)
option(EPUB_BUILD_EXAMPLES "Build example programs" ON)
option(EPUB_BUILD_LIBRARY_ONLY "Build only the library, skip tests and examples" OFF)

# =============================================================================
# Compiler Options (includes sanitizers and warnings)
# =============================================================================
include(CompilerOptions)

# =============================================================================
# Find Dependencies
# =============================================================================
find_package(Threads REQUIRED)
find_package(LibZip REQUIRED)
find_package(PugiXML REQUIRED)
find_package(Gumbo REQUIRED)

# =============================================================================
# Library Configuration
# =============================================================================
set(EPUB_PARSER_SOURCES
    src/container/zip_archive.cpp
    src/structure/opf_parser.cpp
    src/structure/package_document.cpp
    src/content/html_parser.cpp
    src/epub_document.cpp
    src/error.cpp
)

set(EPUB_PARSER_HEADERS
    include/epub_parser/export.h
    include/epub_parser/error.h
    include/epub_parser/epub_document.h
    include/epub_parser/container/zip_archive.h
    include/epub_parser/structure/opf_parser.h
    include/epub_parser/structure/package_document.h
    include/epub_parser/structure/manifest.h
    include/epub_parser/structure/spine.h
    include/epub_parser/content/html_parser.h
)

# Create library target (only one type at a time is supported)
if(EPUB_BUILD_SHARED)
    add_library(epub-parser-lib SHARED ${EPUB_PARSER_SOURCES})
    target_compile_definitions(epub-parser-lib PRIVATE EPUB_PARSER_BUILD_SHARED)
else()
    add_library(epub-parser-lib STATIC ${EPUB_PARSER_SOURCES})
    set_target_properties(epub-parser-lib PROPERTIES OUTPUT_NAME epub-parser)
endif()

# Library target properties
target_include_directories(epub-parser-lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(epub-parser-lib
    PUBLIC
        LibZip::LibZip
        PugiXML::PugiXML
        Gumbo::Gumbo
        Threads::Threads
)

# Set library version
set_target_properties(epub-parser-lib PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    OUTPUT_NAME epub-parser
)

# =============================================================================
# Testing
# =============================================================================
if(EPUB_BUILD_TESTS AND NOT EPUB_BUILD_LIBRARY_ONLY)
    enable_testing()
    add_subdirectory(tests)
endif()

# =============================================================================
# Examples
# =============================================================================
if(EPUB_BUILD_EXAMPLES AND NOT EPUB_BUILD_LIBRARY_ONLY)
    add_subdirectory(examples)
endif()

# =============================================================================
# Installation
# =============================================================================
include(GNUInstallDirs)

install(TARGETS epub-parser-lib
    EXPORT epub-parser-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT epub-parser-targets
    FILE epub-parser-targets.cmake
    NAMESPACE EPubParser::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/epub-parser
)

# =============================================================================
# Package Configuration
# =============================================================================
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/epub-parser-config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/epub-parser-config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/epub-parser
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/epub-parser-config-version.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/epub-parser-config.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/epub-parser-config-version.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/epub-parser
)

# =============================================================================
# Summary
# =============================================================================
message(STATUS "")
message(STATUS "EPUB Parser Configuration Summary:")
message(STATUS "  Version:         ${PROJECT_VERSION}")
message(STATUS "  C++ Standard:    ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type:      ${CMAKE_BUILD_TYPE}")
message(STATUS "  Sanitizers:      ${EPUB_ENABLE_SANITIZERS}")
message(STATUS "  Library Only:    ${EPUB_BUILD_LIBRARY_ONLY}")
message(STATUS "  Build Static:    ${EPUB_BUILD_STATIC}")
message(STATUS "  Build Shared:    ${EPUB_BUILD_SHARED}")
message(STATUS "  Build Tests:     ${EPUB_BUILD_TESTS}")
message(STATUS "  Build Examples:  ${EPUB_BUILD_EXAMPLES}")
message(STATUS "")
message(STATUS "Dependencies:")
message(STATUS "  libzip:   ${LIBZIP_VERSION} (${LIBZIP_LIBRARIES})")
message(STATUS "  pugixml:  ${PugiXML_VERSION}")
message(STATUS "  gumbo:    ${GUMBO_VERSION}")
message(STATUS "")
