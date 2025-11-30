#include "parser_test_accessor.hpp"
#include <gtest/gtest.h>


TEST(ParseHex4, ShouldParseAllCombinations) {
    char digits_lower[6];
    char digits_upper[6];
    
    for (unsigned int number = 0; number <= 0xFFFF; number++) {
        int len_lower = std::sprintf(digits_lower, "%.4x", number);
        int len_upper = std::sprintf(digits_upper, "%.4X", number);
        
        ASSERT_EQ(len_lower, 4) << "sprintf failed for lower";
        ASSERT_EQ(len_upper, 4) << "sprintf failed for upper";

        uint32_t res_lower = cjson_test::ParserTestAccessor::parse_hex4(digits_lower);
        uint32_t res_upper = cjson_test::ParserTestAccessor::parse_hex4(digits_upper);

        ASSERT_EQ(res_lower, number) << "Failed to parse lowercase: " << digits_lower;
        ASSERT_EQ(res_upper, number) << "Failed to parse uppercase: " << digits_upper;
    }
}

TEST(ParseHex4, ShouldParseMixedCase) {
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("beef"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("beeF"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("beEf"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("beEF"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("bEef"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("bEeF"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("bEEf"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("bEEF"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("Beef"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("BeeF"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("BeEf"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("BeEF"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("BEef"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("BEeF"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("BEEf"));
    EXPECT_EQ(0xBEEF, cjson_test::ParserTestAccessor::parse_hex4("BEEF"));
}