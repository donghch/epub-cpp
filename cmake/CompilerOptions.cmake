# =============================================================================
# Compiler Options Module
# =============================================================================
# Configures compiler warnings, standards compliance, and sanitizers
# =============================================================================

# =============================================================================
# Compiler Warnings
# =============================================================================
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(EPUB_WARNING_FLAGS
        -Wall
        -Wextra
        -Wpedantic
        -Werror
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wcast-align
        -Wunused
        -Woverloaded-virtual
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -Wimplicit-fallthrough
    )
    
    # Additional flags for Clang
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        list(APPEND EPUB_WARNING_FLAGS
            -Wextra-semi
            -Wdeprecated
            -Wnewline-eof
        )
    endif()
    
    # GCC-specific warnings
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        list(APPEND EPUB_WARNING_FLAGS
            -Wmisleading-indentation
            -Wduplicated-cond
            -Wduplicated-branches
            -Wlogical-op
        )
    endif()
endif()

# =============================================================================
# Sanitizers
# =============================================================================
if(EPUB_ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    message(STATUS "Enabling sanitizers (AddressSanitizer, UndefinedBehaviorSanitizer)")
    
    set(EPUB_SANITIZER_FLAGS
        -fsanitize=address
        -fsanitize=undefined
        -fno-sanitize-recover=all
        -fno-omit-frame-pointer
        -fno-common
    )
    
    # ThreadSanitizer is mutually exclusive with AddressSanitizer
    # Enable only if explicitly requested
    option(EPUB_ENABLE_TSAN "Enable ThreadSanitizer (incompatible with ASan)" OFF)
    if(EPUB_ENABLE_TSAN)
        message(STATUS "Enabling ThreadSanitizer (disabling AddressSanitizer)")
        list(REMOVE_ITEM EPUB_SANITIZER_FLAGS -fsanitize=address)
        list(APPEND EPUB_SANITIZER_FLAGS -fsanitize=thread)
    endif()
endif()

# =============================================================================
# Apply Flags to Targets
# =============================================================================
function(epub_parser_set_warnings target)
    target_compile_options(${target} PRIVATE ${EPUB_WARNING_FLAGS})
endfunction()

function(epub_parser_enable_sanitizers target)
    if(EPUB_ENABLE_SANITIZERS AND EPUB_SANITIZER_FLAGS)
        target_compile_options(${target} PRIVATE ${EPUB_SANITIZER_FLAGS})
        target_link_options(${target} PRIVATE ${EPUB_SANITIZER_FLAGS})
    endif()
endfunction()

# =============================================================================
# Apply to All Targets
# =============================================================================
# These will be applied to the main library and tests
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

# Set flags for the main library (applied after target is created)
if(TARGET epub-parser-lib)
    epub_parser_set_warnings(epub-parser-lib)
    epub_parser_enable_sanitizers(epub-parser-lib)
endif()
