#ifndef PDF_DOCUMENT_H
#define PDF_DOCUMENT_H

#include "pdf_parser.h"
#include "pdf_object.h"
#include "pdf_stream.h"
#include <string>
#include <memory>
#include <map>
#include <vector>

namespace pdf {

struct PDFVersion {
    int major;
    int minor;
    
    PDFVersion(int maj = 1, int min = 4) : major(maj), minor(min) {}
    std::string to_string() const;
};

class PDFDocument {
private:
    std::string file_path_;
    std::string content_;
    PDFVersion version_;
    std::map<int, std::shared_ptr<PDFObject>> objects_;
    std::shared_ptr<PDFObject> catalog_;
    std::shared_ptr<PDFObject> trailer_;
    
    bool load_file();
    void parse_header();
    void parse_body();
    void parse_xref();
    void parse_trailer();
    
    std::shared_ptr<PDFObject> resolve_reference(std::shared_ptr<PDFObject> obj) const;

public:
    PDFDocument();
    explicit PDFDocument(const std::string& file_path);
    
    bool open(const std::string& file_path);
    void parse();
    
    const PDFVersion& version() const { return version_; }
    const std::map<int, std::shared_ptr<PDFObject>>& objects() const { return objects_; }
    std::shared_ptr<PDFObject> get_object(int obj_num) const;
    
    std::shared_ptr<PDFObject> catalog() const { return catalog_; }
    std::shared_ptr<PDFObject> trailer() const { return trailer_; }
    
    int page_count() const;
    std::vector<std::shared_ptr<PDFObject>> get_pages() const;
    std::string extract_text() const;
    
    bool is_valid() const;
    std::string get_info() const;
};

} // namespace pdf

#endif // PDF_DOCUMENT_H