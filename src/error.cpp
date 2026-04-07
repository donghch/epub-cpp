#include "epub_parser/error.h"

#include <string>

namespace epub {
namespace parser {

namespace {

// =============================================================================
// EPUB Error Category
// =============================================================================
class EPUBErrorCategory : public std::error_category {
public:
    [[nodiscard]] const char* name() const noexcept override {
        return "epub";
    }
    
    [[nodiscard]] std::string message(int ev) const override {
        switch (static_cast<ErrorCode>(ev)) {
            case ErrorCode::Success:
                return "Success";
            case ErrorCode::InvalidContainer:
                return "Invalid EPUB container";
            case ErrorCode::ZipError:
                return "ZIP archive error";
            case ErrorCode::MimetypeMismatch:
                return "Mimetype does not match expected value";
            case ErrorCode::FileNotFound:
                return "File not found in archive";
            case ErrorCode::PathTraversalAttempt:
                return "Path traversal attempt detected";
            case ErrorCode::XMLParseError:
                return "XML parsing error";
            case ErrorCode::InvalidOPF:
                return "Invalid OPF (Package Document)";
            case ErrorCode::MissingManifest:
                return "Missing manifest in OPF";
            case ErrorCode::MissingSpine:
                return "Missing spine in OPF";
            case ErrorCode::InvalidMetadata:
                return "Invalid metadata in OPF";
            case ErrorCode::HTMLParseError:
                return "HTML parsing error";
            case ErrorCode::InvalidXHTML:
                return "Invalid XHTML content";
            case ErrorCode::ResourceNotFound:
                return "Resource not found";
            case ErrorCode::OutOfMemory:
                return "Out of memory";
            case ErrorCode::IOError:
                return "I/O error";
            case ErrorCode::InvalidArgument:
                return "Invalid argument";
            case ErrorCode::NotImplemented:
                return "Feature not implemented";
            default:
                return "Unknown error";
        }
    }
};

} // anonymous namespace

// =============================================================================
// Error Category Singleton
// =============================================================================
const std::error_category& epub_error_category() {
    static EPUBErrorCategory category;
    return category;
}

} // namespace parser
} // namespace epub
