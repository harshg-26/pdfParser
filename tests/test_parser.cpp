#include "pdf_parser.h"
#include "pdf_exception.h"
#include <iostream>
#include <cassert>

namespace pdf_test {

// Test helper
void assert_test(bool condition, const std::string& test_name) {
    if (condition) {
        std::cout << "[PASS] " << test_name << std::endl;
    } else {
        std::cout << "[FAIL] " << test_name << std::endl;
        throw std::runtime_error("Test failed: " + test_name);
    }
}

// PASS_TO_PASS: Valid input that should succeed
void test_parse_integer_pass() {
    std::string content = "42";
    pdf::PDFParser parser(content);
    
    auto obj = parser.parse_object();
    assert_test(obj != nullptr, "Parse integer - object not null");
    assert_test(obj->is_integer(), "Parse integer - is integer type");
    assert_test(obj->as_integer() == 42, "Parse integer - correct value");
}

// PASS_TO_PASS: Valid boolean parsing
void test_parse_boolean_pass() {
    std::string content = "true false";
    pdf::PDFParser parser(content);
    
    auto obj1 = parser.parse_object();
    assert_test(obj1->is_boolean(), "Parse boolean - first is boolean");
    assert_test(obj1->as_boolean() == true, "Parse boolean - true value");
    
    auto obj2 = parser.parse_object();
    assert_test(obj2->is_boolean(), "Parse boolean - second is boolean");
    assert_test(obj2->as_boolean() == false, "Parse boolean - false value");
}

// PASS_TO_PASS: Valid array parsing
void test_parse_array_pass() {
    std::string content = "[1 2 3 /Name (string)]";
    pdf::PDFParser parser(content);
    
    auto obj = parser.parse_object();
    assert_test(obj->is_array(), "Parse array - is array type");
    
    const auto& arr = obj->as_array();
    assert_test(arr.size() == 5, "Parse array - correct size");
    assert_test(arr[0]->is_integer(), "Parse array - first element is integer");
    assert_test(arr[3]->is_name(), "Parse array - fourth element is name");
    assert_test(arr[4]->is_string(), "Parse array - fifth element is string");
}

// PASS_TO_PASS: Valid dictionary parsing
void test_parse_dictionary_pass() {
    std::string content = "<< /Type /Page /Count 10 >>";
    pdf::PDFParser parser(content);
    
    auto obj = parser.parse_object();
    assert_test(obj->is_dictionary(), "Parse dictionary - is dictionary type");
    
    auto type_obj = obj->get("Type");
    assert_test(type_obj != nullptr, "Parse dictionary - Type key exists");
    assert_test(type_obj->is_name(), "Parse dictionary - Type is name");
    assert_test(type_obj->as_name() == "Page", "Parse dictionary - Type value correct");
    
    auto count_obj = obj->get("Count");
    assert_test(count_obj != nullptr, "Parse dictionary - Count key exists");
    assert_test(count_obj->is_integer(), "Parse dictionary - Count is integer");
    assert_test(count_obj->as_integer() == 10, "Parse dictionary - Count value correct");
}

// PASS_TO_PASS: Valid reference parsing
void test_parse_reference_pass() {
    std::string content = "42 0 R";
    pdf::PDFParser parser(content);
    
    auto obj = parser.parse_object();
    assert_test(obj->is_reference(), "Parse reference - is reference type");
    assert_test(obj->object_number() == 42, "Parse reference - object number correct");
    assert_test(obj->generation_number() == 0, "Parse reference - generation number correct");
}

// PASS_TO_PASS: Nested structures
void test_parse_nested_pass() {
    std::string content = "<< /Array [1 [2 3] 4] /Dict << /Inner true >> >>";
    pdf::PDFParser parser(content);
    
    auto obj = parser.parse_object();
    assert_test(obj->is_dictionary(), "Parse nested - root is dictionary");
    
    auto array_obj = obj->get("Array");
    assert_test(array_obj->is_array(), "Parse nested - Array is array");
    assert_test(array_obj->as_array().size() == 3, "Parse nested - Array has 3 elements");
    
    auto nested_array = array_obj->as_array()[1];
    assert_test(nested_array->is_array(), "Parse nested - nested element is array");
    
    auto dict_obj = obj->get("Dict");
    assert_test(dict_obj->is_dictionary(), "Parse nested - Dict is dictionary");
    
    auto inner_obj = dict_obj->get("Inner");
    assert_test(inner_obj->is_boolean(), "Parse nested - Inner is boolean");
}

// FAIL_TO_PASS: Invalid syntax should throw exception
void test_parse_invalid_syntax_fail() {
    std::string content = "<< /Type >>";  // Missing value
    pdf::PDFParser parser(content);
    
    bool exception_thrown = false;
    try {
        parser.parse_object();
    } catch (const pdf::ParseException&) {
        exception_thrown = true;
    }
    
    assert_test(exception_thrown, "Parse invalid syntax - exception thrown");
}

// FAIL_TO_PASS: Malformed array should fail
void test_parse_malformed_array_fail() {
    std::string content = "[1 2 3";  // Missing closing bracket
    pdf::PDFParser parser(content);
    
    bool exception_thrown = false;
    try {
        parser.parse_object();
    } catch (const pdf::ParseException&) {
        exception_thrown = true;
    }
    
    assert_test(exception_thrown, "Parse malformed array - exception thrown");
}

// FAIL_TO_PASS: Malformed dictionary should fail
void test_parse_malformed_dict_fail() {
    std::string content = "<< /Key 123";  // Missing closing >>
    pdf::PDFParser parser(content);
    
    bool exception_thrown = false;
    try {
        parser.parse_object();
    } catch (const pdf::ParseException&) {
        exception_thrown = true;
    }
    
    assert_test(exception_thrown, "Parse malformed dictionary - exception thrown");
}

// FAIL_TO_PASS: Invalid reference format
void test_parse_invalid_reference_fail() {
    std::string content = "42 R";  // Missing generation number
    pdf::PDFParser parser(content);
    
    bool exception_thrown = false;
    try {
        parser.parse_object();
    } catch (const pdf::ParseException&) {
        exception_thrown = true;
    }
    
    assert_test(exception_thrown, "Parse invalid reference - exception thrown");
}

void run_all_parser_tests() {
    std::cout << "\n=== Running Parser Tests ===" << std::endl;
    
    // PASS_TO_PASS tests
    test_parse_integer_pass();
    test_parse_boolean_pass();
    test_parse_array_pass();
    test_parse_dictionary_pass();
    test_parse_reference_pass();
    test_parse_nested_pass();
    
    // FAIL_TO_PASS tests
    test_parse_invalid_syntax_fail();
    test_parse_malformed_array_fail();
    test_parse_malformed_dict_fail();
    test_parse_invalid_reference_fail();
    
    std::cout << "=== All Parser Tests Passed ===" << std::endl;
}

} // namespace pdf_test