#ifndef PDF_LEXER_H
#define PDF_LEXER_H

#include <string>
#include <vector>
#include <memory>

namespace pdf {

enum class TokenType {
    EndOfFile,
    Integer,
    Real,
    String,
    Name,
    Boolean,
    Null,
    ArrayStart,    // [
    ArrayEnd,      // ]
    DictStart,     // <<
    DictEnd,       // >>
    ObjStart,      // obj
    ObjEnd,        // endobj
    StreamStart,   // stream
    StreamEnd,     // endstream
    Reference,     // R
    Unknown
};

struct Token {
    TokenType type;
    std::string value;
    size_t position;
    size_t line;

    Token(TokenType t, const std::string& v, size_t pos, size_t ln)
        : type(t), value(v), position(pos), line(ln) {}
};

class PDFLexer {
private:
    std::string content_;
    size_t position_;
    size_t line_;
    std::vector<Token> tokens_;

    char current_char() const;
    char peek_char(size_t offset = 1) const;
    void advance(size_t count = 1);
    void skip_whitespace();
    void skip_comment();
    
    Token read_number();
    Token read_string();
    Token read_name();
    Token read_keyword();
    Token read_hex_string();

    bool is_whitespace(char c) const;
    bool is_delimiter(char c) const;
    bool is_digit(char c) const;
    bool is_hex_digit(char c) const;

public:
    explicit PDFLexer(const std::string& content);
    
    void tokenize();
    const std::vector<Token>& tokens() const { return tokens_; }
    
    Token next_token();
    bool has_more_tokens() const;
    void reset();
    
    size_t current_position() const { return position_; }
    size_t current_line() const { return line_; }
};

} // namespace pdf

#endif // PDF_LEXER_H