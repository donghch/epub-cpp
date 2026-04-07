# =============================================================================
# Find pugixml CMake Module
# =============================================================================
# Locates pugixml library and creates PugiXML::PugiXML imported target
# =============================================================================

include(FindPackageHandleStandardArgs)

# Try pkg-config first
find_package(PkgConfig QUIET)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(PC_PUGIXML QUIET pugixml)
endif()

# Find headers
find_path(PUGIXML_INCLUDE_DIR
    NAMES pugixml.hpp
    HINTS ${PC_PUGIXML_INCLUDEDIR} ${PC_PUGIXML_INCLUDE_DIRS}
    PATH_SUFFIXES pugixml
    DOC "pugixml include directory"
)

# Find library (could be static or shared)
find_library(PUGIXML_LIBRARY
    NAMES pugixml pugixml-static
    HINTS ${PC_PUGIXML_LIBDIR} ${PC_PUGIXML_LIBRARY_DIRS}
    DOC "pugixml library"
)

# Extract version
if(PC_PUGIXML_VERSION)
    set(PUGIXML_VERSION ${PC_PUGIXML_VERSION})
else()
    if(PUGIXML_INCLUDE_DIR AND EXISTS "${PUGIXML_INCLUDE_DIR}/pugixml.hpp")
        file(STRINGS "${PUGIXML_INCLUDE_DIR}/pugixml.hpp" PUGIXML_VERSION_LINE
            REGEX "^#define[ \t]+PUGIXML_VERSION[ \t]+")
        if(PUGIXML_VERSION_LINE)
            string(REGEX MATCH "[0-9]+[.][0-9]+[.][0-9]+" PUGIXML_VERSION "${PUGIXML_VERSION_LINE}")
        endif()
        unset(PUGIXML_VERSION_LINE)
    endif()
endif()

# Handle standard arguments
find_package_handle_standard_args(PugiXML
    REQUIRED_VARS PUGIXML_LIBRARY PUGIXML_INCLUDE_DIR
    VERSION_VAR PUGIXML_VERSION
)

# Create imported target
if(PugiXML_FOUND AND NOT TARGET PugiXML::PugiXML)
    add_library(PugiXML::PugiXML UNKNOWN IMPORTED)
    set_target_properties(PugiXML::PugiXML PROPERTIES
        IMPORTED_LOCATION "${PUGIXML_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${PUGIXML_INCLUDE_DIR}"
        INTERFACE_COMPILE_OPTIONS "${PC_PUGIXML_CFLAGS_OTHER}"
    )
endif()

# Mark variables as advanced
mark_as_advanced(PUGIXML_INCLUDE_DIR PUGIXML_LIBRARY)

# Export variables for summary
set(PUGIXML_LIBRARIES ${PUGIXML_LIBRARY})
set(PUGIXML_INCLUDE_DIRS ${PUGIXML_INCLUDE_DIR})
