#include "pdf_parser.h"
#include "pdf_exception.h"

namespace pdf {

PDFParser::PDFParser(const std::string& content)
    : lexer_(content) {
    lexer_.tokenize();
    current_token_ = lexer_.tokens().begin();
    end_token_ = lexer_.tokens().end();
}

const Token& PDFParser::current() const {
    if (current_token_ == end_token_) {
        throw ParseException("Unexpected end of tokens");
    }
    return *current_token_;
}

const Token& PDFParser::peek(size_t offset) const {
    auto it = current_token_;
    for (size_t i = 0; i < offset && it != end_token_; ++i) {
        ++it;
    }
    if (it == end_token_) {
        throw ParseException("Peek beyond end of tokens");
    }
    return *it;
}

void PDFParser::advance() {
    if (current_token_ != end_token_) {
        ++current_token_;
    }
}

bool PDFParser::match(TokenType type) {
    if (current_token_ != end_token_ && current().type == type) {
        advance();
        return true;
    }
    return false;
}

void PDFParser::expect(TokenType type, const std::string& error_msg) {
    if (!match(type)) {
        throw ParseException(error_msg);
    }
}

bool PDFParser::is_reference_pattern() const {
    if (current_token_ == end_token_) return false;
    
    auto it = current_token_;
    if (it->type != TokenType::Integer) return false;
    
    ++it;
    if (it == end_token_ || it->type != TokenType::Integer) return false;
    
    ++it;
    if (it == end_token_ || it->type != TokenType::Reference) return false;
    
    return true;
}

std::shared_ptr<PDFObject> PDFParser::parse_null() {
    expect(TokenType::Null, "Expected null");
    return std::make_shared<PDFObject>(ObjectType::Null);
}

std::shared_ptr<PDFObject> PDFParser::parse_boolean() {
    const Token& token = current();
    expect(TokenType::Boolean, "Expected boolean");
    bool value = (token.value == "true");
    return std::make_shared<PDFObject>(ObjectType::Boolean, value);
}

std::shared_ptr<PDFObject> PDFParser::parse_number() {
    const Token& token = current();
    
    if (token.type == TokenType::Integer) {
        int value = std::stoi(token.value);
        advance();
        return std::make_shared<PDFObject>(ObjectType::Integer, value);
    } else if (token.type == TokenType::Real) {
        double value = std::stod(token.value);
        advance();
        return std::make_shared<PDFObject>(ObjectType::Real, value);
    }
    
    throw ParseException("Expected number");
}

std::shared_ptr<PDFObject> PDFParser::parse_string() {
    const Token& token = current();
    expect(TokenType::String, "Expected string");
    return std::make_shared<PDFObject>(ObjectType::String, token.value);
}

std::shared_ptr<PDFObject> PDFParser::parse_name() {
    const Token& token = current();
    expect(TokenType::Name, "Expected name");
    return std::make_shared<PDFObject>(ObjectType::Name, token.value);
}

std::shared_ptr<PDFObject> PDFParser::parse_array() {
    expect(TokenType::ArrayStart, "Expected '['");
    
    PDFObject::ArrayType array;
    
    while (current().type != TokenType::ArrayEnd) {
        array.push_back(parse_object());
    }
    
    expect(TokenType::ArrayEnd, "Expected ']'");
    
    return std::make_shared<PDFObject>(ObjectType::Array, array);
}

std::shared_ptr<PDFObject> PDFParser::parse_dictionary() {
    expect(TokenType::DictStart, "Expected '<<'");
    
    PDFObject::DictType dict;
    
    while (current().type != TokenType::DictEnd) {
        if (current().type != TokenType::Name) {
            throw ParseException("Expected name in dictionary");
        }
        
        std::string key = current().value;
        advance();
        
        auto value = parse_object();
        dict[key] = value;
    }
    
    expect(TokenType::DictEnd, "Expected '>>'");
    
    return std::make_shared<PDFObject>(ObjectType::Dictionary, dict);
}

std::shared_ptr<PDFObject> PDFParser::parse_reference() {
    int obj_num = std::stoi(current().value);
    advance();
    
    int gen_num = std::stoi(current().value);
    advance();
    
    expect(TokenType::Reference, "Expected 'R'");
    
    auto obj = std::make_shared<PDFObject>(ObjectType::Reference);
    obj->set_reference(obj_num, gen_num);
    
    return obj;
}

std::shared_ptr<PDFObject> PDFParser::parse_indirect_object() {
    int obj_num = std::stoi(current().value);
    advance();
    
    int gen_num = std::stoi(current().value);
    advance();
    
    expect(TokenType::ObjStart, "Expected 'obj'");
    
    auto obj = parse_object();
    obj->set_reference(obj_num, gen_num);
    
    expect(TokenType::ObjEnd, "Expected 'endobj'");
    
    object_cache_[obj_num] = obj;
    
    return obj;
}

std::shared_ptr<PDFObject> PDFParser::parse_object() {
    if (current_token_ == end_token_) {
        throw ParseException("Unexpected end of input");
    }
    
    // Check for indirect object
    if (is_reference_pattern()) {
        return parse_reference();
    }
    
    switch (current().type) {
        case TokenType::Null:
            return parse_null();
        
        case TokenType::Boolean:
            return parse_boolean();
        
        case TokenType::Integer:
        case TokenType::Real:
            return parse_number();
        
        case TokenType::String:
            return parse_string();
        
        case TokenType::Name:
            return parse_name();
        
        case TokenType::ArrayStart:
            return parse_array();
        
        case TokenType::DictStart:
            return parse_dictionary();
        
        default:
            throw ParseException("Unexpected token: " + current().value);
    }
}

std::map<int, std::shared_ptr<PDFObject>> PDFParser::parse_all_objects() {
    object_cache_.clear();
    
    while (current_token_ != end_token_ && current().type != TokenType::EndOfFile) {
        try {
            if (current().type == TokenType::Integer) {
                auto next = peek();
                if (next.type == TokenType::Integer) {
                    auto next_next = peek(2);
                    if (next_next.type == TokenType::ObjStart) {
                        parse_indirect_object();
                        continue;
                    }
                }
            }
            advance();
        } catch (const ParseException& e) {
            // Skip malformed objects
            advance();
        }
    }
    
    return object_cache_;
}

void PDFParser::reset() {
    current_token_ = lexer_.tokens().begin();
}

bool PDFParser::has_more_objects() const {
    return current_token_ != end_token_ && current().type != TokenType::EndOfFile;
}

} // namespace pdf