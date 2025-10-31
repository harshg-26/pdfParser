#include "pdf_document.h"
#include "pdf_exception.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <pdf_file>" << std::endl;
        return 1;
    }
    
    std::string file_path = argv[1];
    
    try {
        pdf::PDFDocument doc(file_path);
        
        std::cout << "Opening PDF: " << file_path << std::endl;
        
        if (!doc.open(file_path)) {
            std::cerr << "Error: Could not open file" << std::endl;
            return 1;
        }
        
        std::cout << "Parsing PDF..." << std::endl;
        doc.parse();
        
        std::cout << "\n=== PDF Information ===" << std::endl;
        std::cout << doc.get_info() << std::endl;
        
        if (doc.is_valid()) {
            std::cout << "\nPDF Version: " << doc.version().to_string() << std::endl;
            std::cout << "Total Objects: " << doc.objects().size() << std::endl;
            std::cout << "Page Count: " << doc.page_count() << std::endl;
            
            auto pages = doc.get_pages();
            std::cout << "Pages Found: " << pages.size() << std::endl;
        } else {
            std::cout << "\nWarning: PDF may be malformed or incomplete" << std::endl;
        }
        
    } catch (const pdf::PDFException& e) {
        std::cerr << "PDF Error: " << e.what() << std::endl;
        std::cerr << "Error Code: " << e.error_code() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}