#include "JsonParser.hpp"
#include "fast_float/fast_float.h"
using namespace cjson;

Value cjson::JsonParser::parse_number()
{
    const char* start = json_.data() + offset_;
    const char* end = json_.data() + json_.size();

    double value = 0.0;

    auto result = fast_float::from_chars(start, end, value, fast_float::chars_format::general);

    if (result.ec == std::errc()) {

        offset_ += (result.ptr - start);

        return Value(value);
    }


    throw std::runtime_error("Invalid number format");
}

uint32_t cjson::JsonParser::parse_hex4(std::string_view s)
{
    if (s.size() < 4) {
        throw std::runtime_error("Hex string too short");
    }

    uint32_t h = 0;
    for (int i = 0; i < 4; ++i) {
        char c = s[i];
        h <<= 4;
        if (c >= '0' && c <= '9')      h += (c - '0');
        else if (c >= 'A' && c <= 'F') h += (10 + c - 'A');
        else if (c >= 'a' && c <= 'f') h += (10 + c - 'a');
        else throw std::runtime_error("Invalid hex char");
    }
    return h;
}
