#include <gtest/gtest.h>

#include "epub_parser/content/html_parser.h"

using namespace epub::parser::content;

class HTMLParserTest : public ::testing::Test {
protected:
    const char* kSimpleHTML = R"(<!DOCTYPE html>
<html lang="en">
<head>
    <title>Test Document</title>
    <link rel="stylesheet" href="style.css"/>
</head>
<body>
    <h1>Main Heading</h1>
    <p>A paragraph with <a href="page2.xhtml">a link</a>.</p>
    <img src="image.jpg" alt="Test image"/>
    <h2>Subheading</h2>
</body>
</html>)";
};

TEST_F(HTMLParserTest, ParsesValidHTML) {
    HTMLDocument doc(kSimpleHTML);
    EXPECT_TRUE(doc.has_root());
    EXPECT_FALSE(doc.in_quirks_mode());
}

TEST_F(HTMLParserTest, ExtractsTitle) {
    HTMLDocument doc(kSimpleHTML);
    auto title = doc.get_title();
    ASSERT_TRUE(title.has_value());
    EXPECT_EQ(title.value(), "Test Document");
}

TEST_F(HTMLParserTest, ExtractsLanguage) {
    HTMLDocument doc(kSimpleHTML);
    auto lang = doc.get_language();
    ASSERT_TRUE(lang.has_value());
    EXPECT_EQ(lang.value(), "en");
}

TEST_F(HTMLParserTest, ExtractsLinks) {
    HTMLDocument doc(kSimpleHTML);
    auto links = doc.extract_links();
    
    ASSERT_EQ(links.size(), 1);
    EXPECT_EQ(links[0], "page2.xhtml");
}

TEST_F(HTMLParserTest, ExtractsStylesheets) {
    HTMLDocument doc(kSimpleHTML);
    auto stylesheets = doc.extract_stylesheet_links();
    
    ASSERT_EQ(stylesheets.size(), 1);
    EXPECT_EQ(stylesheets[0], "style.css");
}

TEST_F(HTMLParserTest, ExtractsImages) {
    HTMLDocument doc(kSimpleHTML);
    auto images = doc.extract_image_sources();
    
    ASSERT_EQ(images.size(), 1);
    EXPECT_EQ(images[0], "image.jpg");
}

TEST_F(HTMLParserTest, ExtractsHeadings) {
    HTMLDocument doc(kSimpleHTML);
    auto headings = doc.get_heading_hierarchy();
    
    ASSERT_EQ(headings.size(), 2);
    EXPECT_EQ(headings[0], "Main Heading");
    EXPECT_EQ(headings[1], "Subheading");
}

TEST_F(HTMLParserTest, MoveSemantics) {
    HTMLDocument doc1(kSimpleHTML);
    EXPECT_TRUE(doc1.has_root());
    
    HTMLDocument doc2(std::move(doc1));
    EXPECT_TRUE(doc2.has_root());
    // doc1 should be in moved-from state
}
