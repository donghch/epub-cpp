# =============================================================================
# Test Configuration
# =============================================================================

find_package(GTest REQUIRED)

# =============================================================================
# Test Executable
# =============================================================================
set(TEST_SOURCES
    test_main.cpp
    container/test_zip_archive.cpp
    structure/test_opf_parser.cpp
    structure/test_package_document.cpp
    content/test_html_parser.cpp
    test_epub_document.cpp
    epub_tests.cpp
)

add_executable(epub-parser-tests ${TEST_SOURCES})

target_link_libraries(epub-parser-tests
    PRIVATE
        epub-parser-lib
        GTest::gtest
        GTest::gtest_main
)

# Define test data directory
target_compile_definitions(epub-parser-tests PRIVATE
    TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
    EPUB_TESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/epub-tests"
)

# Apply compiler warnings and sanitizers
epub_parser_set_warnings(epub-parser-tests)
epub_parser_enable_sanitizers(epub-parser-tests)

# =============================================================================
# Register Tests with CTest
# =============================================================================
include(GoogleTest)
gtest_discover_tests(epub-parser-tests)

# =============================================================================
# Test Data
# =============================================================================
# Copy test data to build directory
file(COPY data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
