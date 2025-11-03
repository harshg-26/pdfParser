#include "pdf_lexer.h"
#include <iostream>
#include <cassert>

namespace pdf_test {

void assert_test(bool condition, const std::string& test_name);

// PASS_TO_PASS: Valid tokenization of integers
void test_lexer_integers_pass() {
    std::string content = "42 -17 +99 0";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens.size() >= 4, "Lexer integers - minimum token count");
    assert_test(tokens[0].type == pdf::TokenType::Integer, "Lexer integers - first is integer");
    assert_test(tokens[0].value == "42", "Lexer integers - first value correct");
    assert_test(tokens[1].type == pdf::TokenType::Integer, "Lexer integers - second is integer");
    assert_test(tokens[1].value == "-17", "Lexer integers - second value correct");
}

// PASS_TO_PASS: Valid tokenization of real numbers
void test_lexer_reals_pass() {
    std::string content = "3.14 -0.5 +2.718";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens[0].type == pdf::TokenType::Real, "Lexer reals - first is real");
    assert_test(tokens[0].value == "3.14", "Lexer reals - first value correct");
    assert_test(tokens[1].type == pdf::TokenType::Real, "Lexer reals - second is real");
}

// PASS_TO_PASS: Valid string tokenization
void test_lexer_strings_pass() {
    std::string content = "(Hello World) (Escaped\\(parens\\))";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens[0].type == pdf::TokenType::String, "Lexer strings - first is string");
    assert_test(tokens[0].value == "Hello World", "Lexer strings - first value correct");
    assert_test(tokens[1].type == pdf::TokenType::String, "Lexer strings - second is string");
}

// PASS_TO_PASS: Valid name tokenization
void test_lexer_names_pass() {
    std::string content = "/Type /Page /Font /F1";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens[0].type == pdf::TokenType::Name, "Lexer names - first is name");
    assert_test(tokens[0].value == "Type", "Lexer names - first value correct");
    assert_test(tokens[1].type == pdf::TokenType::Name, "Lexer names - second is name");
    assert_test(tokens[1].value == "Page", "Lexer names - second value correct");
}

// PASS_TO_PASS: Valid keyword tokenization
void test_lexer_keywords_pass() {
    std::string content = "true false null obj endobj stream endstream R";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens[0].type == pdf::TokenType::Boolean, "Lexer keywords - true is boolean");
    assert_test(tokens[1].type == pdf::TokenType::Boolean, "Lexer keywords - false is boolean");
    assert_test(tokens[2].type == pdf::TokenType::Null, "Lexer keywords - null is null");
    assert_test(tokens[3].type == pdf::TokenType::ObjStart, "Lexer keywords - obj recognized");
    assert_test(tokens[7].type == pdf::TokenType::Reference, "Lexer keywords - R recognized");
}

// PASS_TO_PASS: Valid delimiter tokenization
void test_lexer_delimiters_pass() {
    std::string content = "[ ] << >> ( )";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens[0].type == pdf::TokenType::ArrayStart, "Lexer delimiters - [ recognized");
    assert_test(tokens[1].type == pdf::TokenType::ArrayEnd, "Lexer delimiters - ] recognized");
    assert_test(tokens[2].type == pdf::TokenType::DictStart, "Lexer delimiters - << recognized");
    assert_test(tokens[3].type == pdf::TokenType::DictEnd, "Lexer delimiters - >> recognized");
}

// PASS_TO_PASS: Comment skipping
void test_lexer_comments_pass() {
    std::string content = "42 % This is a comment\n/Name";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens[0].type == pdf::TokenType::Integer, "Lexer comments - integer before comment");
    assert_test(tokens[1].type == pdf::TokenType::Name, "Lexer comments - name after comment");
}

// PASS_TO_PASS: Whitespace handling
void test_lexer_whitespace_pass() {
    std::string content = "  42  \n  /Name  \t  true  ";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens.size() >= 3, "Lexer whitespace - correct token count");
    assert_test(tokens[0].type == pdf::TokenType::Integer, "Lexer whitespace - integer found");
    assert_test(tokens[1].type == pdf::TokenType::Name, "Lexer whitespace - name found");
    assert_test(tokens[2].type == pdf::TokenType::Boolean, "Lexer whitespace - boolean found");
}

// FAIL_TO_PASS: Empty input handling
void test_lexer_empty_input_pass() {
    std::string content = "";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens.size() == 1, "Lexer empty - single EOF token");
    assert_test(tokens[0].type == pdf::TokenType::EndOfFile, "Lexer empty - EOF token");
}

// FAIL_TO_PASS: Only whitespace and comments
void test_lexer_whitespace_only_pass() {
    std::string content = "   \n  \t  % comment\n  ";
    pdf::PDFLexer lexer(content);
    lexer.tokenize();
    
    const auto& tokens = lexer.tokens();
    assert_test(tokens.size() == 1, "Lexer whitespace only - single EOF token");
    assert_test(tokens[0].type == pdf::TokenType::EndOfFile, "Lexer whitespace only - EOF token");
}

void run_all_lexer_tests() {
    std::cout << "\n=== Running Lexer Tests ===" << std::endl;
    
    // PASS_TO_PASS tests
    test_lexer_integers_pass();
    test_lexer_reals_pass();
    test_lexer_strings_pass();
    test_lexer_names_pass();
    test_lexer_keywords_pass();
    test_lexer_delimiters_pass();
    test_lexer_comments_pass();
    test_lexer_whitespace_pass();
    
    // FAIL_TO_PASS tests (edge cases that should succeed)
    test_lexer_empty_input_pass();
    test_lexer_whitespace_only_pass();
    
    std::cout << "=== All Lexer Tests Passed ===" << std::endl;
}

} // namespace pdf_test