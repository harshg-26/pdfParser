#ifndef PDF_PARSER_H
#define PDF_PARSER_H

#include "pdf_lexer.h"
#include "pdf_object.h"
#include <memory>
#include <map>

namespace pdf {

class PDFParser {
private:
    PDFLexer lexer_;
    std::vector<Token>::const_iterator current_token_;
    std::vector<Token>::const_iterator end_token_;
    std::map<int, std::shared_ptr<PDFObject>> object_cache_;

    const Token& current() const;
    const Token& peek(size_t offset = 1) const;
    void advance();
    bool match(TokenType type);
    void expect(TokenType type, const std::string& error_msg);

    std::shared_ptr<PDFObject> parse_null();
    std::shared_ptr<PDFObject> parse_boolean();
    std::shared_ptr<PDFObject> parse_number();
    std::shared_ptr<PDFObject> parse_string();
    std::shared_ptr<PDFObject> parse_name();
    std::shared_ptr<PDFObject> parse_array();
    std::shared_ptr<PDFObject> parse_dictionary();
    std::shared_ptr<PDFObject> parse_reference();
    std::shared_ptr<PDFObject> parse_indirect_object();

    bool is_reference_pattern() const;

public:
    explicit PDFParser(const std::string& content);
    
    std::shared_ptr<PDFObject> parse_object();
    std::map<int, std::shared_ptr<PDFObject>> parse_all_objects();
    
    void reset();
    bool has_more_objects() const;
};

} // namespace pdf

#endif // PDF_PARSER_H