#include "pdf_object.h"
#include "pdf_exception.h"
#include <sstream>

namespace pdf {

PDFObject::PDFObject()
    : type_(ObjectType::Null), value_(nullptr), obj_number_(-1), gen_number_(0) {}

PDFObject::PDFObject(ObjectType type)
    : type_(type), obj_number_(-1), gen_number_(0) {
    switch (type) {
        case ObjectType::Null: value_ = nullptr; break;
        case ObjectType::Boolean: value_ = false; break;
        case ObjectType::Integer: value_ = 0; break;
        case ObjectType::Real: value_ = 0.0; break;
        case ObjectType::String: value_ = std::string(); break;
        case ObjectType::Name: value_ = std::string(); break;
        case ObjectType::Array: value_ = ArrayType(); break;
        case ObjectType::Dictionary: value_ = DictType(); break;
        default: value_ = nullptr;
    }
}

PDFObject::PDFObject(ObjectType type, ValueType value)
    : type_(type), value_(std::move(value)), obj_number_(-1), gen_number_(0) {}

void PDFObject::set_reference(int obj_num, int gen_num) {
    type_ = ObjectType::Reference;
    obj_number_ = obj_num;
    gen_number_ = gen_num;
}

bool PDFObject::as_boolean() const {
    if (!is_boolean()) throw PDFException("Object is not a boolean");
    return std::get<bool>(value_);
}

int PDFObject::as_integer() const {
    if (!is_integer()) throw PDFException("Object is not an integer");
    return std::get<int>(value_);
}

double PDFObject::as_real() const {
    if (!is_real()) throw PDFException("Object is not a real number");
    return std::get<double>(value_);
}

std::string PDFObject::as_string() const {
    if (!is_string()) throw PDFException("Object is not a string");
    return std::get<std::string>(value_);
}

std::string PDFObject::as_name() const {
    if (!is_name()) throw PDFException("Object is not a name");
    return std::get<std::string>(value_);
}

const PDFObject::ArrayType& PDFObject::as_array() const {
    if (!is_array()) throw PDFException("Object is not an array");
    return std::get<ArrayType>(value_);
}

const PDFObject::DictType& PDFObject::as_dictionary() const {
    if (!is_dictionary()) throw PDFException("Object is not a dictionary");
    return std::get<DictType>(value_);
}

std::shared_ptr<PDFObject> PDFObject::get(const std::string& key) const {
    if (!is_dictionary()) return nullptr;
    const auto& dict = as_dictionary();
    auto it = dict.find(key);
    return (it != dict.end()) ? it->second : nullptr;
}

void PDFObject::set(const std::string& key, std::shared_ptr<PDFObject> value) {
    if (!is_dictionary()) throw PDFException("Object is not a dictionary");
    auto& dict = std::get<DictType>(value_);
    dict[key] = value;
}

std::string PDFObject::to_string() const {
    std::ostringstream oss;
    
    switch (type_) {
        case ObjectType::Null:
            oss << "null";
            break;
        case ObjectType::Boolean:
            oss << (as_boolean() ? "true" : "false");
            break;
        case ObjectType::Integer:
            oss << as_integer();
            break;
        case ObjectType::Real:
            oss << as_real();
            break;
        case ObjectType::String:
            oss << "(" << as_string() << ")";
            break;
        case ObjectType::Name:
            oss << "/" << as_name();
            break;
        case ObjectType::Array: {
            oss << "[";
            const auto& arr = as_array();
            for (size_t i = 0; i < arr.size(); ++i) {
                if (i > 0) oss << " ";
                oss << arr[i]->to_string();
            }
            oss << "]";
            break;
        }
        case ObjectType::Dictionary: {
            oss << "<<";
            const auto& dict = as_dictionary();
            for (const auto& [key, val] : dict) {
                oss << "/" << key << " " << val->to_string() << " ";
            }
            oss << ">>";
            break;
        }
        case ObjectType::Reference:
            oss << obj_number_ << " " << gen_number_ << " R";
            break;
        default:
            oss << "unknown";
    }
    
    return oss.str();
}

} // namespace pdf