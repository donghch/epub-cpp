#include <gtest/gtest.h>

#include <filesystem>

#include "epub_parser/epub_document.h"
#include "epub_parser/error.h"

using namespace epub::parser;

class EPUBTestsTest : public ::testing::Test {
protected:
    std::filesystem::path test_data_dir_{TEST_DATA_DIR};
    std::filesystem::path epub_tests_dir_{test_data_dir_ / "epub-tests"};
};

// =============================================================================
// Content Tests (CSS Fonts)
// =============================================================================

TEST_F(EPUBTestsTest, cnt_css_fonts_ot_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-css-fonts_ot.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_css_fonts_tt_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-css-fonts_tt.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_css_fonts_woff_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-css-fonts_woff.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_css_fonts_woff2_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-css-fonts_woff2.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Content Tests (MathML, SVG, XHTML)
// =============================================================================

TEST_F(EPUBTestsTest, cnt_mathml_support_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-mathml-support.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_svg_css_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-svg-css.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_svg_css_inclusion_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-svg-css-inclusion.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_svg_css_reference_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-svg-css-reference.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_svg_embedded_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-svg-embedded.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_svg_support_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-svg-support.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, cnt_xhtml_support_ParseSucceeds) {
    auto path = epub_tests_dir_ / "cnt-xhtml-support.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// CSS Tests (epub-* properties)
// =============================================================================

TEST_F(EPUBTestsTest, css_epub_hyphens_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-hyphens.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_line_break_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-line-break.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_text_align_last_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-text-align-last.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_text_combine_horizontal_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-text-combine-horizontal.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_text_emphasis_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-text-emphasis.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_text_orientation_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-text-orientation.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_text_transform_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-text-transform.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_text_underline_position_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-text-underline-position.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_word_break_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-word-break.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, css_epub_writing_mode_ParseSucceeds) {
    auto path = epub_tests_dir_ / "css-epub-writing-mode.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// OCF Tests
// =============================================================================

TEST_F(EPUBTestsTest, ocf_package_arbitrary_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-package_arbitrary.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_package_multiple_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-package_multiple.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Layout Tests (Fixed Layout)
// =============================================================================

TEST_F(EPUBTestsTest, lay_fxl_layout_default_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-layout-default.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_layout_pre_paginated_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-layout-pre-paginated.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_layout_pre_paginated_spreads_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-layout-pre-paginated-spreads.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_orientation_default_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-orientation-default.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_orientation_landscape_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-orientation-landscape.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_page_spread_combined_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-page-spread-combined.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_page_spread_left_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-page-spread-left.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_page_spread_right_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-page-spread-right.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_spread_auto_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-spread-auto.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_spread_both_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-spread-both.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_spread_default_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-spread-default.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_spread_landscape_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-spread-landscape.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_spread_none_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-spread-none.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_svg_icb_multi_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-svg-icb_multi.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_xhtml_icb_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-xhtml-icb.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_xhtml_icb_device_sizes_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-xhtml-icb_device_sizes.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_xhtml_icb_invalid_meta_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-xhtml-icb_invalid_meta.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_xhtml_icb_multi_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-xhtml-icb_multi.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_xhtml_icb_multi_declarations_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-xhtml-icb_multi_declarations.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_xhtml_icb_repeated_in_meta_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-xhtml-icb_repeated-in-meta.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_fxl_xhtml_icb_units_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-fxl-xhtml-icb_units.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Layout Tests (Page Layout)
// =============================================================================

TEST_F(EPUBTestsTest, lay_page_layout_both_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-page-layout-both.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_embedded_images_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-embedded-images.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_images_in_spine_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-images-in-spine.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_images_mixed_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-images-mixed.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_layout_default_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-layout-default.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_layout_duplication_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-layout-duplication.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_layout_pre_paginated_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-layout-pre-paginated.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_layout_pre_paginated_spreads_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-layout-pre-paginated-spreads.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_page_spread_combined_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-page-spread-combined.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_page_spread_left_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-page-spread-left.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_page_spread_right_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-page-spread-right.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_spine_overrides_behave_as_global_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-spine-overrides_behave-as-global.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_spine_overrides_behave_as_global_bis_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-spine-overrides_behave-as-global-bis.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_spread_none_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-spread-none.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_svg_icb_multi_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-svg-icb_multi.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_page_layout_both_spread_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-page-layout-both-spread.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_xhtml_icb_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-xhtml-icb.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_xhtml_icb_invalid_meta_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-xhtml-icb_invalid_meta.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_xhtml_icb_multi_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-xhtml-icb_multi.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_xhtml_icb_multi_declarations_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-xhtml-icb_multi_declarations.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_xhtml_icb_repeated_in_meta_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-xhtml-icb_repeated-in-meta.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_xhtml_icb_units_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-xhtml-icb_units.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pp_embedded_images_svg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pp-embedded-images-svg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_viewport_meta_prop_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-viewport-meta-prop.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_reflow_align_x_center_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-reflow-align-x-center.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_rendition_flow_pre_pag_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-rendition-flow-pre-pag.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_roll_embedded_images_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-roll-embedded-images.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_roll_images_in_spine_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-roll-images-in-spine.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_roll_images_mixed_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-roll-images-mixed.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pkg_flow_paginated_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pkg-flow-paginated.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pkg_flow_scrolled_continuous_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pkg-flow-scrolled-continuous.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, lay_pkg_flow_scrolled_doc_ParseSucceeds) {
    auto path = epub_tests_dir_ / "lay-pkg-flow-scrolled-doc.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Media Overlays Tests
// =============================================================================

TEST_F(EPUBTestsTest, mol_audio_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-audio.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_audio_exceeding_clipend_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-audio-exceeding-clipend.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_audio_no_clipbegin_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-audio-no-clipbegin.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_audio_no_clipend_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-audio-no-clipend.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_css_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-css.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_ignore_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-ignore.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_navigation_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-navigation.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_support_xhtml_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-support_xhtml.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_support_xhtml_fxl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-support_xhtml-fxl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_support_xhtml_load_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-support_xhtml-load.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_support_xhtml_load_fxl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-support_xhtml-load-fxl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_support_xhtml_load_next_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-support_xhtml-load-next.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_support_xhtml_load_next_fxl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-support_xhtml-load-next-fxl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_timing_synchronization_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-timing-synchronization.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_timing_synchronization_fxl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-timing-synchronization_fxl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_timing_synchronization_multiple_audio_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-timing-synchronization_multiple_audio.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_timing_synchronization_multiple_audio_fxl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-timing-synchronization_multiple_audio-fxl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_timing_synchronization_svg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-timing-synchronization_svg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_timing_synchronization_svg_fxl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-timing-synchronization_svg-fxl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_tts_multi_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-tts_multi.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, mol_tts_single_ParseSucceeds) {
    auto path = epub_tests_dir_ / "mol-tts_single.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Navigation Tests
// =============================================================================

TEST_F(EPUBTestsTest, nav_access_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-access.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_activation_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-activation.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_non_text_img_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-non-text_img.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_non_text_img_title_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-non-text_img_title.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_spine_in_spine_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-spine_in-spine.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_spine_in_spine_hidden_toc_css_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-spine_in-spine-hidden-toc-css.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_spine_in_spine_hidden_toc_html_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-spine_in-spine-hidden-toc-html.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_spine_in_spine_no_list_style_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-spine_in-spine-no-list-style.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, nav_spine_not_in_spine_ParseSucceeds) {
    auto path = epub_tests_dir_ / "nav-spine_not-in-spine.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// OCF (Container) Tests
// =============================================================================

TEST_F(EPUBTestsTest, ocf_font_obfuscation_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-font_obfuscation.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_font_obfuscation_bis_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-font_obfuscation_bis.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Package Tests
// =============================================================================

TEST_F(EPUBTestsTest, pkg_creator_order_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-creator-order.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_auto_root_rtl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir-auto_root-rtl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_auto_root_unset_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir-auto_root-unset.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_but_not_content_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir_but_not_content.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_creator_rtl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir_creator-rtl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_rtl_root_ltr_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir_rtl-root-ltr.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_rtl_root_unset_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir_rtl-root-unset.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_unset_root_rtl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir_unset-root-rtl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_dir_unset_root_unset_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-dir_unset-root-unset.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_lang_but_not_content_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-lang_but_not_content.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_linked_records_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-linked-records.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_manifest_unlisted_resource_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-manifest-unlisted-resource.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_meta_unknown_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-meta-unknown.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_meta_whitespace_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-meta-whitespace.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_duplicate_item_hyperlink_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-duplicate-item-hyperlink.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_duplicate_item_rendering_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-duplicate-item-rendering.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_duplicate_item_ui_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-duplicate-item-ui.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_nonlinear_activation_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-nonlinear-activation.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_order_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-order.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_order_svg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-order-svg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_progression_default_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-progression-default.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_progression_pre_paginated_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-progression-pre-paginated.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_progression_ltr_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-progression_ltr.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_progression_rtl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-progression_rtl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_spine_unknown_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-spine-unknown.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_title_order_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-title-order.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_unique_id_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-unique-id.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_unique_id_duplicate_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-unique-id_duplicate.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_version_backward_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-version-backward.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_collections_unknown_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-collections-unknown.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pkg_manifest_unknown_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pkg-manifest-unknown.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Platform Scripting Support Tests
// =============================================================================

TEST_F(EPUBTestsTest, pss_support_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pss-support.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pss_support_ignore_title_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pss-support_ignore-title.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Publication Tests
// =============================================================================

TEST_F(EPUBTestsTest, pub_cmt_avif_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-avif.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_gif_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-gif.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_jpeg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-jpeg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_jxl_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-jxl.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_mp3_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-mp3.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_mp4_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-mp4.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_opus_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-opus.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_png_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-png.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_svg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-svg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_cmt_webp_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-cmt-webp.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_data_urls_browsing_context_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-data-urls_browsing-context.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_data_urls_top_level_content_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-data-urls_top-level-content.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_external_links_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-external-links.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_external_links_consent_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-external-links_consent.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_file_urls_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-file-urls.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_foreign_bad_fallback_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-foreign_bad-fallback.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_foreign_image_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-foreign_image.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_foreign_json_spine_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-foreign_json-spine.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_foreign_xml_spine_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-foreign_xml-spine.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_foreign_xml_suffix_spine_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-foreign_xml-suffix-spine.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_xml_external_id_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-xml-external-id.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_xml_names_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-xml-names.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_xml_non_validating_comment_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-xml-non-validating_comment.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, pub_xml_non_validating_unclosed_ParseSucceeds) {
    auto path = epub_tests_dir_ / "pub-xml-non-validating_unclosed.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Scripting Tests
// =============================================================================

TEST_F(EPUBTestsTest, scr_not_support_ccscript_modify_host_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-not-support_ccscript-modify-host.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_not_support_ccscript_modify_size_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-not-support_ccscript-modify-size.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_readingsystem_features_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-readingsystem-features.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_readingsystem_support_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-readingsystem-support.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_readingsystem_support_iframe_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-readingsystem-support_iframe.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_readingsystem_support_iframe_svg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-readingsystem-support_iframe_svg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_readingsystem_support_svg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-readingsystem-support_svg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_storage_delete_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-storage-delete.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_fallback_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support-fallback.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_iframe_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support_iframe.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_origin_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support_origin.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_origin_unique_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support_origin_unique.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_scrolled_continuous_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support_scrolled-continuous.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_scrolled_doc_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support_scrolled-doc.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, scr_support_svg_ParseSucceeds) {
    auto path = epub_tests_dir_ / "scr-support_svg.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Security Tests
// =============================================================================

TEST_F(EPUBTestsTest, sec_untrusted_consent_network_ParseSucceeds) {
    auto path = epub_tests_dir_ / "sec-untrusted-consent_network.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, sec_untrusted_consent_scripting_ParseSucceeds) {
    auto path = epub_tests_dir_ / "sec-untrusted-consent_scripting.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// OCF Tests
// =============================================================================

TEST_F(EPUBTestsTest, ocf_metainf_inc_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-metainf-inc.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_metainf_manifest_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-metainf-manifest.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_link_leaking_relative_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_link-leaking-relative.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_link_path_absolute_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_link-path-absolute.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_link_relative_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_link-relative.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_manifest_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_manifest.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_origin_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_origin.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_parse_leaking_relative_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_parse-leaking-relative.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_parse_path_absolute_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_parse-path-absolute.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_url_relative_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-url_relative.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_zip_comp_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-zip-comp.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, ocf_zip_mult_ParseSucceeds) {
    auto path = epub_tests_dir_ / "ocf-zip-mult.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

// =============================================================================
// Template Tests
// =============================================================================

TEST_F(EPUBTestsTest, xx_epub_template_ParseSucceeds) {
    auto path = epub_tests_dir_ / "xx-epub-template.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}

TEST_F(EPUBTestsTest, xx_fixed_layout_template_ParseSucceeds) {
    auto path = epub_tests_dir_ / "xx-fixed-layout-template.epub";
    EPUBDocument doc(path);
    Error error = doc.parse();
    EXPECT_TRUE(error.ok()) << "Failed to parse: " << path.string() << " - " << error.to_string();
    EXPECT_TRUE(doc.is_parsed());
}
