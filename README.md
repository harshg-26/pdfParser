# PDF Parser - C++ Implementation

A lightweight, efficient PDF parser written in C++ for parsing and extracting information from PDF files.

## Features

- Parse PDF file structure
- Extract text content
- Handle PDF objects (dictionaries, arrays, streams)
- Support for basic PDF 1.4 specification
- Comprehensive error handling
- Unit tested with pass-to-pass and fail-to-pass scenarios

## Building


## Running


## Testing


## Requirements

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.10+

## Architecture

- **pdf_lexer**: Tokenizes PDF content
- **pdf_parser**: Parses PDF structure
- **pdf_object**: Represents PDF objects
- **pdf_stream**: Handles PDF streams
- **pdf_document**: High-level document interface

## License

MIT License