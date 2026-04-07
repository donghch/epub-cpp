# Test EPUB Files

This directory contains test EPUB files and related test data.

## Creating Test EPUBs

Test EPUBs should be minimal valid EPUB 3.0 or EPUB 2.0 files for testing various parser features.

## Structure

- `minimal_epub3.epub` - Minimal valid EPUB 3.3 file with navigation document
- `valid_epub2.epub` - Minimal valid EPUB 2.0 file  
- `invalid_*.epub` - Intentionally invalid files for error testing
- `xml/` - Raw XML files for testing parsers without ZIP overhead
- `minimal_epub3/` - Source files for minimal_epub3.epub

## Manual EPUB Creation

An EPUB is a ZIP file with specific contents:

```
mimetype                 # Must be first, uncompressed
META-INF/
  container.xml          # Points to OPF file
OEBPS/
  content.opf            # Package document
  toc.ncx                # NCX navigation (EPUB 2 only)
  nav.xhtml              # HTML5 navigation (EPUB 3 only)
  chapter1.xhtml         # Content files
  ...
```

## Creating from Command Line

```bash
mkdir -p mybook/META-INF mybook/OEBPS
echo "application/epub+zip" > mybook/mimetype

# Create container.xml, content.opf, and content files...

cd mybook
zip -X0 ../test.epub mimetype
zip -Xr ../test.epub META-INF OEBPS
```
