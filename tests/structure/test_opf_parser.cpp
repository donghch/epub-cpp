#include <gtest/gtest.h>

#include "epub_parser/structure/opf_parser.h"
#include "epub_parser/structure/package_document.h"

using namespace epub::parser::structure;

class OPFParserTest : public ::testing::Test {
protected:
    // Sample EPUB 3 OPF content
    const char* kValidOPF3 = R"(<?xml version="1.0" encoding="UTF-8"?>
<package version="3.0" xml:lang="en" xmlns="http://www.idpf.org/2007/opf">
    <metadata>
        <dc:title>Test Book</dc:title>
        <dc:creator>Test Author</dc:creator>
        <dc:identifier id="book-id">urn:isbn:1234567890</dc:identifier>
        <dc:language>en</dc:language>
    </metadata>
    <manifest>
        <item id="nav" href="nav.xhtml" media-type="application/xhtml+xml" properties="nav"/>
        <item id="chapter1" href="chapter1.xhtml" media-type="application/xhtml+xml"/>
        <item id="cover" href="cover.jpg" media-type="image/jpeg" properties="cover-image"/>
    </manifest>
    <spine>
        <itemref idref="chapter1"/>
    </spine>
</package>)";
};

TEST_F(OPFParserTest, ParsesValidOPF3) {
    auto result = OPFParser::parse(kValidOPF3);
    ASSERT_TRUE(result.has_value());
    
    const auto& pkg = result.value();
    EXPECT_EQ(pkg.version(), "3.0");
    EXPECT_TRUE(pkg.is_epub3());
}

TEST_F(OPFParserTest, ExtractsMetadata) {
    auto result = OPFParser::parse(kValidOPF3);
    ASSERT_TRUE(result.has_value());
    
    const auto& pkg = result.value();
    EXPECT_EQ(pkg.title(), "Test Book");
    EXPECT_EQ(pkg.language(), "en");
}

TEST_F(OPFParserTest, ParsesManifest) {
    auto result = OPFParser::parse(kValidOPF3);
    ASSERT_TRUE(result.has_value());
    
    const auto& pkg = result.value();
    EXPECT_EQ(pkg.manifest().size(), 3);
    
    auto nav_item = pkg.find_manifest_item("nav");
    ASSERT_TRUE(nav_item.has_value());
    EXPECT_EQ(nav_item.value().href, "nav.xhtml");
    EXPECT_TRUE(nav_item.value().is_navigation_document());
}

TEST_F(OPFParserTest, RejectsInvalidXML) {
    const char* invalid_xml = "<not-valid>unclosed";
    auto result = OPFParser::parse(invalid_xml);
    EXPECT_FALSE(result.has_value());
}

TEST_F(OPFParserTest, RejectsMissingManifest) {
    const char* no_manifest = R"(<?xml version="1.0"?>
<package version="3.0">
    <metadata><dc:title>Test</dc:title></metadata>
    <spine></spine>
</package>)";
    auto result = OPFParser::parse(no_manifest);
    EXPECT_FALSE(result.has_value());
}

TEST_F(OPFParserTest, RejectsMissingSpine) {
    const char* no_spine = R"(<?xml version="1.0"?>
<package version="3.0">
    <metadata><dc:title>Test</dc:title></metadata>
    <manifest></manifest>
</package>)";
    auto result = OPFParser::parse(no_spine);
    EXPECT_FALSE(result.has_value());
}
