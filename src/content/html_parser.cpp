#include "epub_parser/content/html_parser.h"

#include <algorithm>
#include <cstring>

namespace epub {
namespace parser {
namespace content {

// =============================================================================
// HTMLDocument Implementation
// =============================================================================

HTMLDocument::HTMLDocument(const std::string& html) {
    output_ = gumbo_parse(html.c_str());
}

HTMLDocument::~HTMLDocument() {
    if (output_ != nullptr) {
        gumbo_destroy_output(&kGumboDefaultOptions, output_);
    }
}

HTMLDocument::HTMLDocument(HTMLDocument&& other) noexcept : output_(other.output_) {
    other.output_ = nullptr;
}

HTMLDocument& HTMLDocument::operator=(HTMLDocument&& other) noexcept {
    if (this != &other) {
        if (output_ != nullptr) {
            gumbo_destroy_output(&kGumboDefaultOptions, output_);
        }
        output_ = other.output_;
        other.output_ = nullptr;
    }
    return *this;
}

bool HTMLDocument::in_quirks_mode() const noexcept {
    if (output_ == nullptr) return false;
    return output_->document->v.document.doc_type_quirks_mode == GUMBO_DOCTYPE_QUIRKS;
}

std::vector<std::string> HTMLDocument::extract_links() const {
    std::vector<std::string> links;
    traverse_nodes([&links](GumboNode* node) {
        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_A) {
            GumboAttribute* href = gumbo_get_attribute(&node->v.element.attributes, "href");
            if (href != nullptr && href->value != nullptr) {
                links.emplace_back(href->value);
            }
        }
    });
    return links;
}

std::vector<std::string> HTMLDocument::extract_stylesheet_links() const {
    std::vector<std::string> stylesheets;
    traverse_nodes([&stylesheets](GumboNode* node) {
        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_LINK) {
            GumboAttribute* rel = gumbo_get_attribute(&node->v.element.attributes, "rel");
            GumboAttribute* href = gumbo_get_attribute(&node->v.element.attributes, "href");
            if (rel != nullptr && href != nullptr && 
                std::strstr(rel->value, "stylesheet") != nullptr) {
                stylesheets.emplace_back(href->value);
            }
        }
    });
    return stylesheets;
}

std::vector<std::string> HTMLDocument::extract_script_sources() const {
    std::vector<std::string> scripts;
    traverse_nodes([&scripts](GumboNode* node) {
        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_SCRIPT) {
            GumboAttribute* src = gumbo_get_attribute(&node->v.element.attributes, "src");
            if (src != nullptr && src->value != nullptr) {
                scripts.emplace_back(src->value);
            }
        }
    });
    return scripts;
}

std::vector<std::string> HTMLDocument::extract_image_sources() const {
    std::vector<std::string> images;
    traverse_nodes([&images](GumboNode* node) {
        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_IMG) {
            GumboAttribute* src = gumbo_get_attribute(&node->v.element.attributes, "src");
            if (src != nullptr && src->value != nullptr) {
                images.emplace_back(src->value);
            }
        }
    });
    return images;
}

std::optional<std::string> HTMLDocument::get_title() const {
    if (output_ == nullptr || output_->root == nullptr) {
        return std::nullopt;
    }
    
    // Find <head> element
    GumboNode* root = output_->root;
    if (root->type != GUMBO_NODE_ELEMENT || root->v.element.tag != GUMBO_TAG_HTML) {
        return std::nullopt;
    }
    
    GumboVector* children = &root->v.element.children;
    for (unsigned int i = 0; i < children->length; ++i) {
        GumboNode* child = static_cast<GumboNode*>(children->data[i]);
        if (child->type == GUMBO_NODE_ELEMENT && child->v.element.tag == GUMBO_TAG_HEAD) {
            // Find <title> in head
            GumboVector* head_children = &child->v.element.children;
            for (unsigned int j = 0; j < head_children->length; ++j) {
                GumboNode* head_child = static_cast<GumboNode*>(head_children->data[j]);
                if (head_child->type == GUMBO_NODE_ELEMENT && 
                    head_child->v.element.tag == GUMBO_TAG_TITLE) {
                    // Get text content
                    if (head_child->v.element.children.length > 0) {
                        GumboNode* text = static_cast<GumboNode*>(head_child->v.element.children.data[0]);
                        if (text->type == GUMBO_NODE_TEXT) {
                            return std::string(text->v.text.text);
                        }
                    }
                }
            }
        }
    }
    
    return std::nullopt;
}

std::optional<std::string> HTMLDocument::get_language() const {
    if (output_ == nullptr || output_->root == nullptr) {
        return std::nullopt;
    }
    
    GumboNode* root = output_->root;
    if (root->type != GUMBO_NODE_ELEMENT || root->v.element.tag != GUMBO_TAG_HTML) {
        return std::nullopt;
    }
    
    GumboAttribute* lang = gumbo_get_attribute(&root->v.element.attributes, "lang");
    if (lang != nullptr && lang->value != nullptr) {
        return std::string(lang->value);
    }
    
    GumboAttribute* xml_lang = gumbo_get_attribute(&root->v.element.attributes, "xml:lang");
    if (xml_lang != nullptr && xml_lang->value != nullptr) {
        return std::string(xml_lang->value);
    }
    
    return std::nullopt;
}

std::vector<std::string> HTMLDocument::get_meta_properties(const std::string& property) const {
    std::vector<std::string> values;
    traverse_nodes([&values, &property](GumboNode* node) {
        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_META) {
            GumboAttribute* prop = gumbo_get_attribute(&node->v.element.attributes, "property");
            if (prop != nullptr && prop->value == property) {
                GumboAttribute* content = gumbo_get_attribute(&node->v.element.attributes, "content");
                if (content != nullptr && content->value != nullptr) {
                    values.emplace_back(content->value);
                }
            }
        }
    });
    return values;
}

std::vector<std::string> HTMLDocument::get_heading_hierarchy() const {
    std::vector<std::string> headings;
    traverse_nodes([&headings](GumboNode* node) {
        if (node->type == GUMBO_NODE_ELEMENT) {
            GumboTag tag = node->v.element.tag;
            if (tag >= GUMBO_TAG_H1 && tag <= GUMBO_TAG_H6) {
                // Extract text content
                std::string text;
                GumboVector* children = &node->v.element.children;
                for (unsigned int i = 0; i < children->length; ++i) {
                    GumboNode* child = static_cast<GumboNode*>(children->data[i]);
                    if (child->type == GUMBO_NODE_TEXT) {
                        text += child->v.text.text;
                    }
                }
                if (!text.empty()) {
                    headings.emplace_back(text);
                }
            }
        }
    });
    return headings;
}

// =============================================================================
// Traversal Implementation
// =============================================================================

void HTMLDocument::traverse_nodes(std::function<void(GumboNode*)> callback) const {
    if (output_ != nullptr && output_->root != nullptr) {
        traverse_node_impl(output_->root, callback);
    }
}

void HTMLDocument::traverse_node_impl(GumboNode* node, const std::function<void(GumboNode*)>& callback) {
    callback(node);
    
    if (node->type != GUMBO_NODE_ELEMENT) {
        return;
    }
    
    GumboVector* children = &node->v.element.children;
    for (unsigned int i = 0; i < children->length; ++i) {
        traverse_node_impl(static_cast<GumboNode*>(children->data[i]), callback);
    }
}

} // namespace content
} // namespace parser
} // namespace epub
