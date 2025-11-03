#include "pdf_document.h"
#include "pdf_exception.h"
#include <iostream>
#include <fstream>
#include <cassert>

namespace pdf_test {

void assert_test(bool condition, const std::string& test_name);

// Helper to create a minimal valid PDF for testing
void create_test_pdf(const std::string& filename) {
    std::ofstream file(filename);
    file << "%PDF-1.4\n";
    file << "1 0 obj\n";
    file << "<< /Type /Catalog /Pages 2 0 R >>\n";
    file << "endobj\n";
    file << "2 0 obj\n";
    file << "<< /Type /Pages /Kids [3 0 R] /Count 1 >>\n";
    file << "endobj\n";
    file << "3 0 obj\n";
    file << "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] >>\n";
    file << "endobj\n";
    file << "xref\n";
    file << "0 4\n";
    file << "trailer\n";
    file << "<< /Root 1 0 R /Size 4 >>\n";
    file << "startxref\n";
    file << "200\n";
    file << "%%EOF\n";
    file.close();
}

// Helper to create invalid PDF
void create_invalid_pdf(const std::string& filename) {
    std::ofstream file(filename);
    file << "Not a PDF file\n";
    file.close();
}

// PASS_TO_PASS: Valid PDF header parsing
void test_document_header_pass() {
    create_test_pdf("test_valid.pdf");
    
    pdf::PDFDocument doc("test_valid.pdf");
    doc.open("test_valid.pdf");
    
    bool parse_success = true;
    try {
        doc.parse();
    } catch (const pdf::PDFException&) {
        parse_success = false;
    }
    
    assert_test(parse_success, "Document header - parse success");
    assert_test(doc.version().major == 1, "Document header - major version");
    assert_test(doc.version().minor == 4, "Document header - minor version");
    
    std::remove("test_valid.pdf");
}

// PASS_TO_PASS: Valid document structure
void test_document_structure_pass() {
    create_test_pdf("test_structure.pdf");
    
    pdf::PDFDocument doc("test_structure.pdf");
    doc.open("test_structure.pdf");
    doc.parse();
    
    assert_test(doc.is_valid(), "Document structure - is valid");
    assert_test(!doc.objects().empty(), "Document structure - has objects");
    
    std::remove("test_structure.pdf");
}

// PASS_TO_PASS: Object retrieval
void test_document_objects_pass() {
    create_test_pdf("test_objects.pdf");
    
    pdf::PDFDocument doc("test_objects.pdf");
    doc.open("test_objects.pdf");
    doc.parse();
    
    auto obj1 = doc.get_object(1);
    assert_test(obj1 != nullptr, "Document objects - object 1 exists");
    assert_test(obj1->is_dictionary(), "Document objects - object 1 is dictionary");
    
    std::remove("test_objects.pdf");
}

// PASS_TO_PASS: Page count
void test_document_page_count_pass() {
    create_test_pdf("test_pages.pdf");
    
    pdf::PDFDocument doc("test_pages.pdf");
    doc.open("test_pages.pdf");
    doc.parse();
    
    int page_count = doc.page_count();
    assert_test(page_count >= 0, "Document page count - non-negative");
    
    std::remove("test_pages.pdf");
}

// PASS_TO_PASS: Document info
void test_document_info_pass() {
    create_test_pdf("test_info.pdf");
    
    pdf::PDFDocument doc("test_info.pdf");
    doc.open("test_info.pdf");
    doc.parse();
    
    std::string info = doc.get_info();
    assert_test(!info.empty(), "Document info - not empty");
    assert_test(info.find("PDF Version") != std::string::npos, 
                "Document info - contains version");
    
    std::remove("test_info.pdf");
}

// FAIL_TO_PASS: Invalid PDF header should fail
void test_document_invalid_header_fail() {
    create_invalid_pdf("test_invalid.pdf");
    
    pdf::PDFDocument doc("test_invalid.pdf");
    doc.open("test_invalid.pdf");
    
    bool exception_thrown = false;
    try {
        doc.parse();
    } catch (const pdf::InvalidFormatException&) {
        exception_thrown = true;
    }
    
    assert_test(exception_thrown, "Document invalid header - exception thrown");
    assert_test(!doc.is_valid(), "Document invalid header - not valid");
    
    std::remove("test_invalid.pdf");
}

// FAIL_TO_PASS: Non-existent file should fail
void test_document_nonexistent_file_fail() {
    pdf::PDFDocument doc("nonexistent_file.pdf");
    
    bool open_failed = !doc.open("nonexistent_file.pdf");
    assert_test(open_failed, "Document nonexistent file - open failed");
}

// FAIL_TO_PASS: Empty file should fail
void test_document_empty_file_fail() {
    std::ofstream file("test_empty.pdf");
    file.close();
    
    pdf::PDFDocument doc("test_empty.pdf");
    doc.open("test_empty.pdf");
    
    bool exception_thrown = false;
    try {
        doc.parse();
    } catch (const pdf::InvalidFormatException&) {
        exception_thrown = true;
    }
    
    assert_test(exception_thrown, "Document empty file - exception thrown");
    
    std::remove("test_empty.pdf");
}

// FAIL_TO_PASS: Get non-existent object
void test_document_get_invalid_object_fail() {
    create_test_pdf("test_invalid_obj.pdf");
    
    pdf::PDFDocument doc("test_invalid_obj.pdf");
    doc.open("test_invalid_obj.pdf");
    doc.parse();
    
    auto obj = doc.get_object(9999);
    assert_test(obj == nullptr, "Document invalid object - returns null");
    
    std::remove("test_invalid_obj.pdf");
}

void run_all_document_tests() {
    std::cout << "\n=== Running Document Tests ===" << std::endl;
    
    // PASS_TO_PASS tests
    test_document_header_pass();
    test_document_structure_pass();
    test_document_objects_pass();
    test_document_page_count_pass();
    test_document_info_pass();
    
    // FAIL_TO_PASS tests
    test_document_invalid_header_fail();
    test_document_nonexistent_file_fail();
    test_document_empty_file_fail();
    test_document_get_invalid_object_fail();
    
    std::cout << "=== All Document Tests Passed ===" << std::endl;
}

} // namespace pdf_test

// Forward declarations for other test modules
namespace pdf_test {
    void run_all_lexer_tests();
    void run_all_parser_tests();
}

// Main entry point - ONLY ONE
int main() {
    try {
        pdf_test::run_all_document_tests();
        pdf_test::run_all_lexer_tests();
        pdf_test::run_all_parser_tests();
        
        std::cout << "\n=== ALL TESTS PASSED ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failure: " << e.what() << std::endl;
        return 1;
    }
}
