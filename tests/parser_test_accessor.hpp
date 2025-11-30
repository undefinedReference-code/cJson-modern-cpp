#include "JsonParser.hpp"
#include "Value.hpp"

namespace cjson_test {

// frendAccessor
class ParserTestAccessor {
public:
    static cjson::Value parse_number(std::string_view json) {
        cjson::JsonParser p(json);
        return p.parse_number();
    }

        static uint32_t parse_hex4(std::string_view s) {
        return cjson::JsonParser::parse_hex4(s);
    }
    
};

}