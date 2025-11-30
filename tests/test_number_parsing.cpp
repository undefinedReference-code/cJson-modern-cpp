#include <gtest/gtest.h>
#include "parser.hpp"
#include "value.hpp"

using namespace cjson;

namespace cjson_test {

class ParserTestAccessor {
public:
    static Value parse_number(std::string_view json) {
        // frendaccessor
        Parser p(json);
        return p.parse_number();
    }
    
};

}

void AssertParseNumber(const char *string, int expected_int, double expected_real)
{
    Value item;
    bool success = true;
    try {
        item = cjson_test::ParserTestAccessor::parse_number(string);
    } catch (...) {
        success = false;
    }

    EXPECT_TRUE(success) << "Failed to parse number: " << string;
    if (!success) return;

    EXPECT_TRUE(item.is_number()) << "Parsed item is not a number";
    
    EXPECT_EQ(item.as_int(), expected_int) 
        << "Input: " << string << " | Expected Int: " << expected_int << ", Got: " << item.as_int();

    EXPECT_DOUBLE_EQ(item.as_double(), expected_real)
        << "Input: " << string << " | Expected Double: " << expected_real << ", Got: " << item.as_double();
}

void AssertParseBigNumber(const char *string)
{
    bool success = true;
    Value item;
    try {
        item = cjson_test::ParserTestAccessor::parse_number(string);
    } catch (...) {
        success = false;
    }
    EXPECT_TRUE(success) << "Failed to parse big number: " << string;
    EXPECT_TRUE(item.is_number());
}

// --- 测试用例 ---

TEST(ParseNumber, ShouldParseZero) {
    AssertParseNumber("0", 0, 0);
    AssertParseNumber("0.0", 0, 0.0);
    AssertParseNumber("-0", 0, -0.0);
}

TEST(ParseNumber, ShouldParseNegativeIntegers) {
    AssertParseNumber("-1", -1, -1);
    AssertParseNumber("-32768", -32768, -32768.0);
    AssertParseNumber("-2147483648", (int)-2147483648.0, -2147483648.0);
}

TEST(ParseNumber, ShouldParsePositiveIntegers) {
    AssertParseNumber("1", 1, 1);
    AssertParseNumber("32767", 32767, 32767.0);
    AssertParseNumber("2147483647", (int)2147483647.0, 2147483647.0);
}

TEST(ParseNumber, ShouldParsePositiveReals) {
    AssertParseNumber("0.001", 0, 0.001);
    AssertParseNumber("10e-10", 0, 10e-10);
    AssertParseNumber("10E-10", 0, 10e-10);
    
    AssertParseNumber("10e10", INT_MAX, 10e10);
    AssertParseNumber("123e+127", INT_MAX, 123e127);
    AssertParseNumber("123e-128", 0, 123e-128);
}

TEST(ParseNumber, ShouldParseNegativeReals) {
    AssertParseNumber("-0.001", 0, -0.001);
    AssertParseNumber("-10e-10", 0, -10e-10);
    AssertParseNumber("-10E-10", 0, -10e-10);
    
    AssertParseNumber("-10e20", INT_MIN, -10e20);
    AssertParseNumber("-123e+127", INT_MIN, -123e127);
    AssertParseNumber("-123e-128", 0, -123e-128);
}

TEST(ParseNumber, ShouldParseBigNumbers) {
    AssertParseBigNumber("9999999999999999999999999999999999999999999999912345678901234567");
    AssertParseBigNumber("9999999999999999999999999999999999999999999999912345678901234567E10");
    AssertParseBigNumber("999999999999999999999999999999999999999999999991234567890.1234567");
}