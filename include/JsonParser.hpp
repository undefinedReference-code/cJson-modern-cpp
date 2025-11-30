#pragma once

#include "value.hpp"
#include <string_view>

namespace cjson_test {
    class ParserTestAccessor; 
}

namespace cjson {

class JsonParser {
public:
    static Value parse(std::string_view json);

private:
    friend class cjson_test::ParserTestAccessor;

    static uint32_t parse_hex4(std::string_view s);

    explicit JsonParser(std::string_view json) : json_(json), offset_(0) {}

    std::string_view json_; // Zero-copy for input
    size_t offset_;

    char peek() const;
    char advance();
    bool is_at_end() const;
    void skip_whitespace();
    bool match(char expected);

    Value parse_value();
    Value parse_number();
    Value parse_string();
    Value parse_array();  
    Value parse_object();
};

} // namespace cjson