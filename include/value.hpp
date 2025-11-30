#pragma once

#include <variant>
#include <vector>
#include <string>
#include <string_view>
#include <map>
#include <stdexcept>

namespace cjson {

class Value;

using Array = std::vector<Value>;
using Object = std::vector<std::pair<std::string, Value>>;

using VariantType = std::variant<
    std::monostate, // null
    bool,           // true/false
    double,         // number
    std::string,    // string
    Array,          // array
    Object          // object
>;

class Value {
public:

    Value() = default; // null
    
    explicit Value(bool b) : data_(b) {}
    explicit Value(double d) : data_(d) {}
    explicit Value(int i) : data_(static_cast<double>(i)) {} // int
    explicit Value(std::string s) : data_(std::move(s)) {}
    explicit Value(std::string_view s) : data_(std::string(s)) {}
    explicit Value(const char* s) : data_(std::string(s)) {}

    explicit Value(Array a) : data_(std::move(a)) {}
    explicit Value(Object o) : data_(std::move(o)) {}

    // --- Fluent API ---
    static Value null() { return Value(); }
    static Value array() { return Value(Array{}); }
    static Value object() { return Value(Object{}); }
    
    
    static Value parse(std::string_view json);

    bool is_null() const { return std::holds_alternative<std::monostate>(data_); }
    bool is_bool() const { return std::holds_alternative<bool>(data_); }
    bool is_number() const { return std::holds_alternative<double>(data_); }
    bool is_string() const { return std::holds_alternative<std::string>(data_); }
    bool is_array() const { return std::holds_alternative<Array>(data_); }
    bool is_object() const { return std::holds_alternative<Object>(data_); }

    double as_double() const;
    bool as_bool() const;
    int as_int() const;
    const std::string& as_string() const;
    const Array& as_array() const;
    const Object& as_object() const;

    double get_double() const noexcept;

private:
    VariantType data_;
};

} // namespace cjson