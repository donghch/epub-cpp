#pragma once

#include <string>
#include <system_error>
#include <optional>

#include "epub_parser/export.h"

namespace epub {
namespace parser {

// =============================================================================
// Error Codes
// =============================================================================
enum class ErrorCode {
    // Success
    Success = 0,
    
    // Container errors
    InvalidContainer = 100,
    ZipError,
    MimetypeMismatch,
    FileNotFound,
    PathTraversalAttempt,
    
    // Structure errors
    XMLParseError = 200,
    InvalidOPF,
    MissingManifest,
    MissingSpine,
    InvalidMetadata,
    
    // Content errors
    HTMLParseError = 300,
    InvalidXHTML,
    ResourceNotFound,
    
    // General errors
    OutOfMemory = 400,
    IOError,
    InvalidArgument,
    NotImplemented
};

// =============================================================================
// Error Category Declaration
// =============================================================================
EPUB_PARSER_API const std::error_category& epub_error_category();

// =============================================================================
// Error Code Creation
// =============================================================================
inline std::error_code make_error_code(ErrorCode e) {
    return {static_cast<int>(e), epub_error_category()};
}

// =============================================================================
// Error Structure
// =============================================================================
struct Error {
    ErrorCode code;
    std::string message;
    std::string file;
    int line{0};
    
    Error() = default;
    explicit Error(ErrorCode c, std::string m) : code(c), message(std::move(m)) {}
    Error(ErrorCode c, std::string m, std::string f, int l) 
        : code(c), message(std::move(m)), file(std::move(f)), line(l) {}
    
    [[nodiscard]] bool ok() const noexcept { return code == ErrorCode::Success; }
    [[nodiscard]] explicit operator bool() const noexcept { return ok(); }
    
    [[nodiscard]] std::string to_string() const {
        return message.empty() ? make_error_code(code).message() : message;
    }
};

// =============================================================================
// Result Type
// =============================================================================
template<typename T>
class Result {
    std::optional<T> value_;
    Error error_;
    
public:
    Result() = default;
    Result(T val) : value_(std::move(val)) {}  // NOLINT: Allow implicit conversion
    Result(Error err) : error_(std::move(err)) {}  // NOLINT: Allow implicit conversion from Error
    
    [[nodiscard]] bool has_value() const noexcept { return value_.has_value(); }
    [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
    
    [[nodiscard]] T& value() & { return value_.value(); }
    [[nodiscard]] const T& value() const& { return value_.value(); }
    [[nodiscard]] T&& value() && { return std::move(value_.value()); }
    
    [[nodiscard]] const Error& error() const& { return error_; }
    
    [[nodiscard]] T value_or(T default_val) const& {
        return value_.value_or(std::move(default_val));
    }
};

// =============================================================================
// Helper Macros
// =============================================================================
#define EPUB_RETURN_IF_ERROR(expr) \
    do { \
        if (auto _err = (expr); !_err.ok()) return _err; \
    } while(0)

} // namespace parser
} // namespace epub

// =============================================================================
// std::error_code Specialization
// =============================================================================
namespace std {
    template<>
    struct is_error_code_enum<epub::parser::ErrorCode> : std::true_type {};
}
