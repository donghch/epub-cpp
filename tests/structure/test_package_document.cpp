#include <gtest/gtest.h>

#include "epub_parser/structure/package_document.h"

using namespace epub::parser::structure;

class PackageDocumentTest : public ::testing::Test {
protected:
    PackageDocument CreateTestPackage() {
        PackageDocument pkg;
        pkg.set_version("3.0");
        
        // Add metadata
        MetadataEntry title;
        title.property = "title";
        title.value = "Test Book";
        pkg.add_metadata(title);
        
        // Add manifest items
        ManifestItem nav_item;
        nav_item.id = "nav";
        nav_item.href = "nav.xhtml";
        nav_item.media_type = "application/xhtml+xml";
        nav_item.properties = "nav";
        pkg.add_manifest_item(nav_item);
        
        ManifestItem chapter1_item;
        chapter1_item.id = "chapter1";
        chapter1_item.href = "chapter1.xhtml";
        chapter1_item.media_type = "application/xhtml+xml";
        pkg.add_manifest_item(chapter1_item);
        
        ManifestItem cover_item;
        cover_item.id = "cover";
        cover_item.href = "cover.jpg";
        cover_item.media_type = "image/jpeg";
        cover_item.properties = "cover-image";
        pkg.add_manifest_item(cover_item);
        
        // Add spine items
        SpineItem spine_item;
        spine_item.idref = "chapter1";
        pkg.add_spine_item(spine_item);
        
        return pkg;
    }
};

TEST_F(PackageDocumentTest, VersionDetection) {
    auto pkg = CreateTestPackage();
    EXPECT_EQ(pkg.version(), "3.0");
    EXPECT_TRUE(pkg.is_epub3());
}

TEST_F(PackageDocumentTest, FindManifestItemById) {
    auto pkg = CreateTestPackage();
    
    auto nav = pkg.find_manifest_item("nav");
    ASSERT_TRUE(nav.has_value());
    EXPECT_EQ(nav.value().href, "nav.xhtml");
    
    auto missing = pkg.find_manifest_item("nonexistent");
    EXPECT_FALSE(missing.has_value());
}

TEST_F(PackageDocumentTest, FindManifestItemByHref) {
    auto pkg = CreateTestPackage();
    
    auto item = pkg.find_manifest_item_by_href("chapter1.xhtml");
    ASSERT_TRUE(item.has_value());
    EXPECT_EQ(item.value().id, "chapter1");
}

TEST_F(PackageDocumentTest, NavigationDocumentDetection) {
    auto pkg = CreateTestPackage();
    
    auto nav = pkg.get_toc_item();
    ASSERT_TRUE(nav.has_value());
    EXPECT_EQ(nav.value().id, "nav");
    EXPECT_TRUE(nav.value().is_navigation_document());
}

TEST_F(PackageDocumentTest, CoverImageDetection) {
    auto pkg = CreateTestPackage();
    
    auto cover = pkg.find_manifest_item("cover");
    ASSERT_TRUE(cover.has_value());
    EXPECT_TRUE(cover.value().is_cover_image());
}

TEST_F(PackageDocumentTest, GetItemsByType) {
    auto pkg = CreateTestPackage();
    
    auto xhtml_items = pkg.get_items_by_type("application/xhtml+xml");
    EXPECT_EQ(xhtml_items.size(), 2);
    
    auto image_items = pkg.get_items_by_type("image/jpeg");
    EXPECT_EQ(image_items.size(), 1);
}

TEST_F(PackageDocumentTest, ReadingOrder) {
    auto pkg = CreateTestPackage();
    
    auto reading_order = pkg.spine();
    EXPECT_EQ(reading_order.size(), 1);
    EXPECT_EQ(reading_order[0].idref, "chapter1");
    EXPECT_TRUE(reading_order[0].linear);
}
