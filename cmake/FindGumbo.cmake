# =============================================================================
# Find gumbo-parser CMake Module
# =============================================================================
# Locates gumbo-parser library and creates Gumbo::Gumbo imported target
# =============================================================================

include(FindPackageHandleStandardArgs)

# Try pkg-config first
find_package(PkgConfig QUIET)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(PC_GUMBO QUIET gumbo)
endif()

# Find headers
find_path(GUMBO_INCLUDE_DIR
    NAMES gumbo.h
    HINTS ${PC_GUMBO_INCLUDEDIR} ${PC_GUMBO_INCLUDE_DIRS}
    DOC "gumbo-parser include directory"
)

# Find library
find_library(GUMBO_LIBRARY
    NAMES gumbo
    HINTS ${PC_GUMBO_LIBDIR} ${PC_GUMBO_LIBRARY_DIRS}
    DOC "gumbo-parser library"
)

# Extract version from header
if(GUMBO_INCLUDE_DIR AND EXISTS "${GUMBO_INCLUDE_DIR}/gumbo.h")
    file(STRINGS "${GUMBO_INCLUDE_DIR}/gumbo.h" GUMBO_VERSION_MAJOR_LINE
        REGEX "^#define[ \t]+GUMBO_MAJOR_VERSION[ \t]+[0-9]+")
    file(STRINGS "${GUMBO_INCLUDE_DIR}/gumbo.h" GUMBO_VERSION_MINOR_LINE
        REGEX "^#define[ \t]+GUMBO_MINOR_VERSION[ \t]+[0-9]+")
    file(STRINGS "${GUMBO_INCLUDE_DIR}/gumbo.h" GUMBO_VERSION_PATCH_LINE
        REGEX "^#define[ \t]+GUMBO_PATCH_VERSION[ \t]+[0-9]+")
    
    if(GUMBO_VERSION_MAJOR_LINE)
        string(REGEX REPLACE "^#define[ \t]+GUMBO_MAJOR_VERSION[ \t]+([0-9]+).*" "\\1"
            GUMBO_VERSION_MAJOR "${GUMBO_VERSION_MAJOR_LINE}")
        string(REGEX REPLACE "^#define[ \t]+GUMBO_MINOR_VERSION[ \t]+([0-9]+).*" "\\1"
            GUMBO_VERSION_MINOR "${GUMBO_VERSION_MINOR_LINE}")
        string(REGEX REPLACE "^#define[ \t]+GUMBO_PATCH_VERSION[ \t]+([0-9]+).*" "\\1"
            GUMBO_VERSION_PATCH "${GUMBO_VERSION_PATCH_LINE}")
        
        set(GUMBO_VERSION "${GUMBO_VERSION_MAJOR}.${GUMBO_VERSION_MINOR}.${GUMBO_VERSION_PATCH}")
    endif()
    
    unset(GUMBO_VERSION_MAJOR_LINE)
    unset(GUMBO_VERSION_MINOR_LINE)
    unset(GUMBO_VERSION_PATCH_LINE)
endif()

# Handle standard arguments
find_package_handle_standard_args(Gumbo
    REQUIRED_VARS GUMBO_LIBRARY GUMBO_INCLUDE_DIR
    VERSION_VAR GUMBO_VERSION
)

# Create imported target
if(Gumbo_FOUND AND NOT TARGET Gumbo::Gumbo)
    add_library(Gumbo::Gumbo UNKNOWN IMPORTED)
    set_target_properties(Gumbo::Gumbo PROPERTIES
        IMPORTED_LOCATION "${GUMBO_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${GUMBO_INCLUDE_DIR}"
        INTERFACE_COMPILE_OPTIONS "${PC_GUMBO_CFLAGS_OTHER}"
    )
endif()

# Mark variables as advanced
mark_as_advanced(GUMBO_INCLUDE_DIR GUMBO_LIBRARY)

# Export variables for summary
set(GUMBO_LIBRARIES ${GUMBO_LIBRARY})
set(GUMBO_INCLUDE_DIRS ${GUMBO_INCLUDE_DIR})
