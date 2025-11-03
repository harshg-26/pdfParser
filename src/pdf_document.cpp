#include "pdf_document.h"
#include "pdf_exception.h"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace pdf {

std::string PDFVersion::to_string() const {
    return std::to_string(major) + "." + std::to_string(minor);
}

PDFDocument::PDFDocument() : version_(1, 4) {}

PDFDocument::PDFDocument(const std::string& file_path)
    : file_path_(file_path), version_(1, 4) {}

bool PDFDocument::load_file() {
    std::ifstream file(file_path_, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    content_ = buffer.str();
    
    return !content_.empty();
}

void PDFDocument::parse_header() {
    if (content_.size() < 8) {
        throw InvalidFormatException("File too small to be a PDF");
    }
    
    if (content_.substr(0, 5) != "%PDF-") {
        throw InvalidFormatException("Invalid PDF header");
    }
    
    size_t version_pos = 5;
    size_t end_pos = content_.find('\n', version_pos);
    std::string version_str = content_.substr(version_pos, end_pos - version_pos);
    
    size_t dot_pos = version_str.find('.');
    if (dot_pos != std::string::npos) {
        version_.major = std::stoi(version_str.substr(0, dot_pos));
        version_.minor = std::stoi(version_str.substr(dot_pos + 1));
    }
}

void PDFDocument::parse_body() {
    PDFParser parser(content_);
    objects_ = parser.parse_all_objects();
}

void PDFDocument::parse_xref() {
    // Find xref table
    size_t xref_pos = content_.rfind("startxref");
    if (xref_pos == std::string::npos) {
        throw InvalidFormatException("No xref table found");
    }
}

void PDFDocument::parse_trailer() {
    size_t trailer_pos = content_.rfind("trailer");
    if (trailer_pos == std::string::npos) {
        return;
    }
    
    // Parse trailer dictionary
    PDFParser parser(content_.substr(trailer_pos));
    try {
        auto token_it = parser.parse_object();
        if (token_it && token_it->is_dictionary()) {
            trailer_ = token_it;
            
            auto root = trailer_->get("Root");
            if (root) {
                catalog_ = root;
            }
        }
    } catch (const ParseException&) {
        // Trailer parsing failed
    }
}

bool PDFDocument::open(const std::string& file_path) {
    file_path_ = file_path;
    return load_file();
}

void PDFDocument::parse() {
    if (content_.empty() && !load_file()) {
        throw PDFException("Cannot parse: file not loaded");
    }
    
    parse_header();
    parse_body();
    parse_xref();
    parse_trailer();
}

std::shared_ptr<PDFObject> PDFDocument::get_object(int obj_num) const {
    auto it = objects_.find(obj_num);
    return (it != objects_.end()) ? it->second : nullptr;
}

std::shared_ptr<PDFObject> PDFDocument::resolve_reference(
    std::shared_ptr<PDFObject> obj) const {
    if (!obj || !obj->is_reference()) {
        return obj;
    }
    
    return get_object(obj->object_number());
}

int PDFDocument::page_count() const {
    if (!catalog_) return 0;
    
    auto catalog_obj = resolve_reference(catalog_);
    if (!catalog_obj) return 0;
    
    auto pages_ref = catalog_obj->get("Pages");
    auto pages = resolve_reference(pages_ref);
    
    if (!pages) return 0;
    
    auto count_obj = pages->get("Count");
    if (count_obj && count_obj->is_integer()) {
        return count_obj->as_integer();
    }
    
    return 0;
}

std::vector<std::shared_ptr<PDFObject>> PDFDocument::get_pages() const {
    std::vector<std::shared_ptr<PDFObject>> pages;
    
    if (!catalog_) return pages;
    
    auto catalog_obj = resolve_reference(catalog_);
    if (!catalog_obj) return pages;
    
    auto pages_ref = catalog_obj->get("Pages");
    auto pages_obj = resolve_reference(pages_ref);
    
    if (!pages_obj) return pages;
    
    auto kids = pages_obj->get("Kids");
    if (kids && kids->is_array()) {
        for (const auto& kid : kids->as_array()) {
            pages.push_back(resolve_reference(kid));
        }
    }
    
    return pages;
}

std::string PDFDocument::extract_text() const {
    // Simplified text extraction
    // In a real implementation, this would parse content streams
    return "Text extraction not fully implemented";
}

bool PDFDocument::is_valid() const {
    return !content_.empty() && 
           content_.substr(0, 5) == "%PDF-" &&
           !objects_.empty();
}

std::string PDFDocument::get_info() const {
    std::ostringstream oss;
    oss << "PDF Version: " << version_.to_string() << "\n";
    oss << "Object Count: " << objects_.size() << "\n";
    oss << "Page Count: " << page_count() << "\n";
    oss << "Valid: " << (is_valid() ? "Yes" : "No") << "\n";
    return oss.str();
}

} // namespace pdf