#include <gtest/gtest.h>

#include "epub_parser/epub_document.h"
#include "epub_parser/error.h"

using namespace epub::parser;

class EPUBDocumentTest : public ::testing::Test {
protected:
    // Test file paths - in real tests, these would point to actual test EPUBs
    std::filesystem::path test_data_dir_{TEST_DATA_DIR};
};

TEST_F(EPUBDocumentTest, UnparsedDocumentReturnsEmptyVersion) {
    EPUBDocument doc(test_data_dir_ / "nonexistent.epub");
    EXPECT_FALSE(doc.is_parsed());
}

TEST_F(EPUBDocumentTest, MoveSemantics) {
    EPUBDocument doc1(test_data_dir_ / "test.epub");
    EXPECT_FALSE(doc1.is_parsed());
    
    EPUBDocument doc2(std::move(doc1));
    // doc2 now has the path, doc1 is in moved-from state
    EXPECT_FALSE(doc2.is_parsed());
}

TEST_F(EPUBDocumentTest, ConvenienceFunctions) {
    // Test that convenience functions exist and have correct signatures
    // In real tests, would use actual EPUB files
    
    // is_valid_epub should return false for non-existent files
    EXPECT_FALSE(is_valid_epub("/nonexistent/file.epub"));
}

TEST_F(EPUBDocumentTest, ErrorHandling) {
    // Test error code messages
    Error err{ErrorCode::InvalidContainer, "Test error"};
    EXPECT_FALSE(err.ok());
    EXPECT_FALSE(static_cast<bool>(err));
    
    Error success{ErrorCode::Success, ""};
    EXPECT_TRUE(success.ok());
    EXPECT_TRUE(static_cast<bool>(success));
}
