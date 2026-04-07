#pragma once

// =============================================================================
// Export Macros
// =============================================================================
// Defines visibility macros for library symbols
// =============================================================================

#ifdef EPUB_PARSER_BUILD_SHARED
    #ifdef _WIN32
        #ifdef EPUB_PARSER_BUILDING
            #define EPUB_PARSER_API __declspec(dllexport)
        #else
            #define EPUB_PARSER_API __declspec(dllimport)
        #endif
    #else
        #ifdef EPUB_PARSER_BUILDING
            #define EPUB_PARSER_API __attribute__((visibility("default")))
        #else
            #define EPUB_PARSER_API
        #endif
    #endif
#else
    #define EPUB_PARSER_API
#endif

// =============================================================================
// Namespace Macro
// =============================================================================
#define EPUB_PARSER_NAMESPACE epub::parser
