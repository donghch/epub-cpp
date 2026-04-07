#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <cstring>

#include "epub_parser/container/zip_archive.h"

namespace epub::parser::container {
namespace fs = std::filesystem;

class ZipArchiveTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Note: In real tests, you'd create actual ZIP files
        // For now, this is a placeholder structure
    }
    
    void TearDown() override {
        // Cleanup - nothing to do since we don't create files
    }
};

TEST_F(ZipArchiveTest, ThrowsOnNonExistentFile) {
    EXPECT_THROW({
        ZipArchive archive(fs::path("/nonexistent/file.zip"));
    }, std::runtime_error);
}

TEST_F(ZipArchiveTest, IsValidPathPreventsTraversal) {
    // These should be rejected by is_valid_path
    EXPECT_FALSE(ZipArchive::is_valid_path("../etc/passwd"));
    EXPECT_FALSE(ZipArchive::is_valid_path("/absolute/path"));
    EXPECT_FALSE(ZipArchive::is_valid_path("C:\\Windows\\file.txt"));
    
    // These should be valid
    EXPECT_TRUE(ZipArchive::is_valid_path("mimetype"));
    EXPECT_TRUE(ZipArchive::is_valid_path("OEBPS/content.xhtml"));
}

} // namespace epub::parser::container
