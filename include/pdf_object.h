#ifndef PDF_OBJECT_H
#define PDF_OBJECT_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <variant>

namespace pdf {

enum class ObjectType {
    Null,
    Boolean,
    Integer,
    Real,
    String,
    Name,
    Array,
    Dictionary,
    Stream,
    Reference
};

class PDFObject {
public:
    using ArrayType = std::vector<std::shared_ptr<PDFObject>>;
    using DictType = std::map<std::string, std::shared_ptr<PDFObject>>;
    using ValueType = std::variant<
        std::nullptr_t,
        bool,
        int,
        double,
        std::string,
        ArrayType,
        DictType
    >;

private:
    ObjectType type_;
    ValueType value_;
    int obj_number_;
    int gen_number_;

public:
    PDFObject();
    explicit PDFObject(ObjectType type);
    PDFObject(ObjectType type, ValueType value);

    ObjectType type() const { return type_; }
    const ValueType& value() const { return value_; }
    
    void set_reference(int obj_num, int gen_num);
    int object_number() const { return obj_number_; }
    int generation_number() const { return gen_number_; }

    // Type checking methods
    bool is_null() const { return type_ == ObjectType::Null; }
    bool is_boolean() const { return type_ == ObjectType::Boolean; }
    bool is_integer() const { return type_ == ObjectType::Integer; }
    bool is_real() const { return type_ == ObjectType::Real; }
    bool is_string() const { return type_ == ObjectType::String; }
    bool is_name() const { return type_ == ObjectType::Name; }
    bool is_array() const { return type_ == ObjectType::Array; }
    bool is_dictionary() const { return type_ == ObjectType::Dictionary; }
    bool is_stream() const { return type_ == ObjectType::Stream; }
    bool is_reference() const { return type_ == ObjectType::Reference; }

    // Value getters
    bool as_boolean() const;
    int as_integer() const;
    double as_real() const;
    std::string as_string() const;
    std::string as_name() const;
    const ArrayType& as_array() const;
    const DictType& as_dictionary() const;

    // Dictionary helpers
    std::shared_ptr<PDFObject> get(const std::string& key) const;
    void set(const std::string& key, std::shared_ptr<PDFObject> value);

    std::string to_string() const;
};

} // namespace pdf

#endif // PDF_OBJECT_H