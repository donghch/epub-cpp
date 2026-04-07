#include "epub_parser/container/zip_archive.h"

#include <algorithm>
#include <cstring>

namespace epub {
namespace parser {
namespace container {

// =============================================================================
// ZipArchive Implementation
// =============================================================================

ZipArchive::ZipArchive(const std::filesystem::path& path) : path_(path) {
    int error_code = 0;
    archive_ = zip_open(path.string().c_str(), ZIP_RDONLY, &error_code);
    if (archive_ == nullptr) {
        throw std::runtime_error("Failed to open ZIP archive: " + path.string());
    }
}

ZipArchive::~ZipArchive() {
    if (archive_ != nullptr) {
        zip_close(archive_);
    }
}

ZipArchive::ZipArchive(ZipArchive&& other) noexcept
    : archive_(other.archive_), path_(std::move(other.path_)) {
    other.archive_ = nullptr;
}

ZipArchive& ZipArchive::operator=(ZipArchive&& other) noexcept {
    if (this != &other) {
        if (archive_ != nullptr) {
            zip_close(archive_);
        }
        archive_ = other.archive_;
        path_ = std::move(other.path_);
        other.archive_ = nullptr;
    }
    return *this;
}

std::size_t ZipArchive::entry_count() const {
    if (archive_ == nullptr) return 0;
    return static_cast<std::size_t>(zip_get_num_entries(archive_, 0));
}

bool ZipArchive::contains(const std::string& name) const {
    if (archive_ == nullptr) return false;
    
    if (!is_valid_path(name)) {
        return false;
    }
    
    struct zip_stat stat;
    return zip_stat(archive_, name.c_str(), 0, &stat) == 0;
}

Result<std::string> ZipArchive::read_file(const std::string& name) const {
    if (archive_ == nullptr) {
        return Error{ErrorCode::InvalidContainer, "Archive not open"};
    }
    
    if (!is_valid_path(name)) {
        return Error{ErrorCode::PathTraversalAttempt, 
                     "Invalid path (possible zip-slip): " + name};
    }
    
    zip_stat_t stat;
    if (zip_stat(archive_, name.c_str(), 0, &stat) != 0) {
        return Error{ErrorCode::FileNotFound, 
                     "File not found in archive: " + name};
    }
    
    zip_file_t* file = zip_fopen(archive_, name.c_str(), 0);
    if (file == nullptr) {
        return Error{ErrorCode::ZipError, 
                     "Failed to open file in archive: " + name};
    }
    
    std::string content;
    content.resize(stat.size);
    
    zip_int64_t bytes_read = zip_fread(file, content.data(), stat.size);
    zip_fclose(file);
    
    if (bytes_read < 0 || static_cast<zip_uint64_t>(bytes_read) != stat.size) {
        return Error{ErrorCode::IOError, 
                     "Failed to read complete file: " + name};
    }
    
    return content;
}

Result<std::vector<std::byte>> ZipArchive::read_file_bytes(const std::string& name) const {
    auto result = read_file(name);
    if (!result.has_value()) {
        return result.error();
    }
    
    const std::string& content = result.value();
    std::vector<std::byte> bytes(content.size());
    std::transform(content.begin(), content.end(), bytes.begin(),
                   [](char c) { return static_cast<std::byte>(c); });
    return bytes;
}

std::vector<std::string> ZipArchive::list_files() const {
    std::vector<std::string> files;
    
    if (archive_ == nullptr) return files;
    
    zip_int64_t num_entries = zip_get_num_entries(archive_, 0);
    for (zip_int64_t i = 0; i < num_entries; ++i) {
        const char* name = zip_get_name(archive_, i, 0);
        if (name != nullptr) {
            files.emplace_back(name);
        }
    }
    
    return files;
}

Result<std::string> ZipArchive::read_mimetype() const {
    return read_file("mimetype");
}

Result<std::string> ZipArchive::read_container_xml() const {
    return read_file("META-INF/container.xml");
}

bool ZipArchive::is_valid_path(const std::string& path) noexcept {
    // Check for path traversal attacks
    if (path.find("..") != std::string::npos) {
        return false;
    }
    
    // Check for absolute paths
    if (!path.empty() && path[0] == '/') {
        return false;
    }
    
    // Check for Windows-style absolute paths
    if (path.size() >= 2 && path[1] == ':') {
        return false;
    }
    
    return true;
}

// =============================================================================
// Helper Functions
// =============================================================================

bool is_epub_file(const std::filesystem::path& path) {
    try {
        ZipArchive archive(path);
        auto mimetype_result = archive.read_mimetype();
        if (!mimetype_result.has_value()) {
            return false;
        }
        
        // EPUB mimetype should be exactly "application/epub+zip"
        // and must be the first file in the archive (uncompressed)
        const std::string& mimetype = mimetype_result.value();
        return mimetype.find("application/epub+zip") != std::string::npos;
    } catch (...) {
        return false;
    }
}

} // namespace container
} // namespace parser
} // namespace epub
