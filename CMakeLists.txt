cmake_minimum_required(VERSION 3.10)
project(PDFParser VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Windows/MinGW specific fixes for linker error 116
if(WIN32 OR MINGW)
    # Increase stack size
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--stack,16777216")
    # Use response files for long command lines
    set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_OBJECTS 1)
    set(CMAKE_CXX_RESPONSE_FILE_LINK_FLAG "@")
    # Static linking to avoid DLL issues
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")
endif()

# Compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/pdf_parser.cpp
    src/pdf_lexer.cpp
    src/pdf_object.cpp
    src/pdf_stream.cpp
    src/pdf_document.cpp
)

# Create library
add_library(pdfparser_lib STATIC ${SOURCES})

# Main executable
add_executable(pdf_parser main.cpp)
target_link_libraries(pdf_parser pdfparser_lib)

# Test executable
add_executable(test_runner
    tests/test_parser.cpp
    tests/test_lexer.cpp
    tests/test_document.cpp
)
target_link_libraries(test_runner pdfparser_lib)

# Enable testing
enable_testing()
add_test(NAME PDFParserTests COMMAND test_runner)
