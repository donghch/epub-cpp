# =============================================================================
# Find libzip CMake Module
# =============================================================================
# Locates libzip library and creates LibZip::LibZip imported target
# =============================================================================

include(FindPackageHandleStandardArgs)

# Try pkg-config first
find_package(PkgConfig QUIET)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(PC_LIBZIP QUIET libzip)
endif()

# Find headers
find_path(LIBZIP_INCLUDE_DIR
    NAMES zip.h
    HINTS ${PC_LIBZIP_INCLUDEDIR} ${PC_LIBZIP_INCLUDE_DIRS}
    PATH_SUFFIXES zip
    DOC "libzip include directory"
)

# Find library
find_library(LIBZIP_LIBRARY
    NAMES zip
    HINTS ${PC_LIBZIP_LIBDIR} ${PC_LIBZIP_LIBRARY_DIRS}
    DOC "libzip library"
)

# Extract version from pkg-config or header
if(PC_LIBZIP_VERSION)
    set(LIBZIP_VERSION ${PC_LIBZIP_VERSION})
else()
    if(LIBZIP_INCLUDE_DIR AND EXISTS "${LIBZIP_INCLUDE_DIR}/zip.h")
        file(STRINGS "${LIBZIP_INCLUDE_DIR}/zip.h" LIBZIP_VERSION_MAJOR_LINE
            REGEX "^#define[ \t]+LIBZIP_VERSION_MAJOR[ \t]+[0-9]+")
        file(STRINGS "${LIBZIP_INCLUDE_DIR}/zip.h" LIBZIP_VERSION_MINOR_LINE
            REGEX "^#define[ \t]+LIBZIP_VERSION_MINOR[ \t]+[0-9]+")
        file(STRINGS "${LIBZIP_INCLUDE_DIR}/zip.h" LIBZIP_VERSION_MICRO_LINE
            REGEX "^#define[ \t]+LIBZIP_VERSION_MICRO[ \t]+[0-9]+")
        
        string(REGEX REPLACE "^#define[ \t]+LIBZIP_VERSION_MAJOR[ \t]+([0-9]+).*" "\\1"
            LIBZIP_VERSION_MAJOR "${LIBZIP_VERSION_MAJOR_LINE}")
        string(REGEX REPLACE "^#define[ \t]+LIBZIP_VERSION_MINOR[ \t]+([0-9]+).*" "\\1"
            LIBZIP_VERSION_MINOR "${LIBZIP_VERSION_MINOR_LINE}")
        string(REGEX REPLACE "^#define[ \t]+LIBZIP_VERSION_MICRO[ \t]+([0-9]+).*" "\\1"
            LIBZIP_VERSION_MICRO "${LIBZIP_VERSION_MICRO_LINE}")
        
        set(LIBZIP_VERSION "${LIBZIP_VERSION_MAJOR}.${LIBZIP_VERSION_MINOR}.${LIBZIP_VERSION_MICRO}")
        unset(LIBZIP_VERSION_MAJOR_LINE)
        unset(LIBZIP_VERSION_MINOR_LINE)
        unset(LIBZIP_VERSION_MICRO_LINE)
    endif()
endif()

# Handle standard arguments
find_package_handle_standard_args(LibZip
    REQUIRED_VARS LIBZIP_LIBRARY LIBZIP_INCLUDE_DIR
    VERSION_VAR LIBZIP_VERSION
)

# Create imported target
if(LibZip_FOUND AND NOT TARGET LibZip::LibZip)
    add_library(LibZip::LibZip UNKNOWN IMPORTED)
    set_target_properties(LibZip::LibZip PROPERTIES
        IMPORTED_LOCATION "${LIBZIP_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${LIBZIP_INCLUDE_DIR}"
        INTERFACE_COMPILE_OPTIONS "${PC_LIBZIP_CFLAGS_OTHER}"
        INTERFACE_LINK_LIBRARIES "${PC_LIBZIP_LIBRARIES}"
    )
endif()

# Mark variables as advanced
mark_as_advanced(LIBZIP_INCLUDE_DIR LIBZIP_LIBRARY)

# Export variables for summary
set(LIBZIP_LIBRARIES ${LIBZIP_LIBRARY})
set(LIBZIP_INCLUDE_DIRS ${LIBZIP_INCLUDE_DIR})
