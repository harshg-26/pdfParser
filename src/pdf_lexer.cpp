#include "pdf_lexer.h"
#include "pdf_exception.h"
#include <cctype>
#include <algorithm>

namespace pdf {

PDFLexer::PDFLexer(const std::string& content)
    : content_(content), position_(0), line_(1) {}

char PDFLexer::current_char() const {
    return (position_ < content_.size()) ? content_[position_] : '\0';
}

char PDFLexer::peek_char(size_t offset) const {
    size_t pos = position_ + offset;
    return (pos < content_.size()) ? content_[pos] : '\0';
}

void PDFLexer::advance(size_t count) {
    for (size_t i = 0; i < count && position_ < content_.size(); ++i) {
        if (content_[position_] == '\n') ++line_;
        ++position_;
    }
}

void PDFLexer::skip_whitespace() {
    while (is_whitespace(current_char())) {
        advance();
    }
}

void PDFLexer::skip_comment() {
    if (current_char() == '%') {
        while (current_char() != '\n' && current_char() != '\0') {
            advance();
        }
    }
}

bool PDFLexer::is_whitespace(char c) const {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\0';
}

bool PDFLexer::is_delimiter(char c) const {
    return c == '(' || c == ')' || c == '<' || c == '>' ||
           c == '[' || c == ']' || c == '{' || c == '}' ||
           c == '/' || c == '%';
}

bool PDFLexer::is_digit(char c) const {
    return c >= '0' && c <= '9';
}

bool PDFLexer::is_hex_digit(char c) const {
    return is_digit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

Token PDFLexer::read_number() {
    size_t start_pos = position_;
    std::string num_str;
    bool is_real = false;
    
    if (current_char() == '+' || current_char() == '-') {
        num_str += current_char();
        advance();
    }
    
    while (is_digit(current_char())) {
        num_str += current_char();
        advance();
    }
    
    if (current_char() == '.') {
        is_real = true;
        num_str += current_char();
        advance();
        
        while (is_digit(current_char())) {
            num_str += current_char();
            advance();
        }
    }
    
    return Token(is_real ? TokenType::Real : TokenType::Integer, 
                 num_str, start_pos, line_);
}

Token PDFLexer::read_string() {
    size_t start_pos = position_;
    std::string str;
    advance(); // skip opening (
    
    int paren_depth = 1;
    while (paren_depth > 0 && current_char() != '\0') {
        if (current_char() == '\\') {
            advance();
            switch (current_char()) {
                case 'n': str += '\n'; break;
                case 'r': str += '\r'; break;
                case 't': str += '\t'; break;
                case 'b': str += '\b'; break;
                case 'f': str += '\f'; break;
                case '(': str += '('; break;
                case ')': str += ')'; break;
                case '\\': str += '\\'; break;
                default: str += current_char();
            }
            advance();
        } else if (current_char() == '(') {
            ++paren_depth;
            str += current_char();
            advance();
        } else if (current_char() == ')') {
            --paren_depth;
            if (paren_depth > 0) str += current_char();
            advance();
        } else {
            str += current_char();
            advance();
        }
    }
    
    return Token(TokenType::String, str, start_pos, line_);
}

Token PDFLexer::read_hex_string() {
    size_t start_pos = position_;
    std::string str;
    advance(); // skip <
    
    while (current_char() != '>' && current_char() != '\0') {
        if (is_hex_digit(current_char())) {
            str += current_char();
        }
        advance();
    }
    
    if (current_char() == '>') advance();
    
    return Token(TokenType::String, str, start_pos, line_);
}

Token PDFLexer::read_name() {
    size_t start_pos = position_;
    std::string name;
    advance(); // skip /
    
    while (!is_whitespace(current_char()) && !is_delimiter(current_char()) 
           && current_char() != '\0') {
        if (current_char() == '#') {
            advance();
            if (is_hex_digit(current_char()) && is_hex_digit(peek_char())) {
                char hex[3] = {current_char(), peek_char(), '\0'};
                name += static_cast<char>(std::stoi(hex, nullptr, 16));
                advance(2);
            }
        } else {
            name += current_char();
            advance();
        }
    }
    
    return Token(TokenType::Name, name, start_pos, line_);
}

Token PDFLexer::read_keyword() {
    size_t start_pos = position_;
    std::string keyword;
    
    while (!is_whitespace(current_char()) && !is_delimiter(current_char())
           && current_char() != '\0') {
        keyword += current_char();
        advance();
    }
    
    TokenType type = TokenType::Unknown;
    
    if (keyword == "true" || keyword == "false") {
        type = TokenType::Boolean;
    } else if (keyword == "null") {
        type = TokenType::Null;
    } else if (keyword == "obj") {
        type = TokenType::ObjStart;
    } else if (keyword == "endobj") {
        type = TokenType::ObjEnd;
    } else if (keyword == "stream") {
        type = TokenType::StreamStart;
    } else if (keyword == "endstream") {
        type = TokenType::StreamEnd;
    } else if (keyword == "R") {
        type = TokenType::Reference;
    }
    
    return Token(type, keyword, start_pos, line_);
}

Token PDFLexer::next_token() {
    skip_whitespace();
    
    while (current_char() == '%') {
        skip_comment();
        skip_whitespace();
    }
    
    if (current_char() == '\0') {
        return Token(TokenType::EndOfFile, "", position_, line_);
    }
    
    size_t start_pos = position_;
    char c = current_char();
    
    // Numbers
    if (is_digit(c) || c == '+' || c == '-') {
        if (c == '+' || c == '-') {
            if (is_digit(peek_char())) {
                return read_number();
            }
        } else {
            return read_number();
        }
    }
    
    // Strings
    if (c == '(') {
        return read_string();
    }
    
    // Names
    if (c == '/') {
        return read_name();
    }
    
    // Arrays
    if (c == '[') {
        advance();
        return Token(TokenType::ArrayStart, "[", start_pos, line_);
    }
    if (c == ']') {
        advance();
        return Token(TokenType::ArrayEnd, "]", start_pos, line_);
    }
    
    // Dictionary or hex string
    if (c == '<') {
        if (peek_char() == '<') {
            advance(2);
            return Token(TokenType::DictStart, "<<", start_pos, line_);
        } else {
            return read_hex_string();
        }
    }
    if (c == '>') {
        if (peek_char() == '>') {
            advance(2);
            return Token(TokenType::DictEnd, ">>", start_pos, line_);
        }
        advance();
        return Token(TokenType::Unknown, ">", start_pos, line_);
    }
    
    // Keywords
    if (std::isalpha(c)) {
        return read_keyword();
    }
    
    advance();
    return Token(TokenType::Unknown, std::string(1, c), start_pos, line_);
}

void PDFLexer::tokenize() {
    tokens_.clear();
    reset();
    
    while (current_char() != '\0') {
        Token token = next_token();
        tokens_.push_back(token);
        if (token.type == TokenType::EndOfFile) break;
    }
}

bool PDFLexer::has_more_tokens() const {
    return position_ < content_.size();
}

void PDFLexer::reset() {
    position_ = 0;
    line_ = 1;
}

} // namespace pdf