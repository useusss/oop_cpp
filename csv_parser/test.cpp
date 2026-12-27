#include "csv_parser.h"

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <tuple>
#include <vector>

namespace {

struct Vec2 {
    int x = 0;
    int y = 0;
    bool operator==(const Vec2& o) const { return x == o.x && y == o.y; }
};

std::istream& operator>>(std::istream& in, Vec2& v) {
    return in >> v.x >> v.y;
}

std::ostream& operator<<(std::ostream& out, const Vec2& v) {
    return out << '[' << v.x << ',' << v.y << ']';
}

void expectCSVErrorAt(const std::string& input,
                      const std::string& expected_prefix,
                      std::size_t skip = 0) {
    std::istringstream in(input);
    CSVParser<int, std::string> parser(in, skip);
    try {
        for (const auto& row : parser) {
            (void)row;
        }
        FAIL() << "Expected CSVError at: " << expected_prefix;
    } catch (const CSVError& e) {
        EXPECT_EQ(std::string(e.what()).rfind(expected_prefix, 0), 0u)
            << "Actual error: " << e.what();
    }
}

} // namespace

TEST(CSVSuite, StrictValueParsing) {
    int n = 0;
    EXPECT_TRUE(fromString("  -42  ", n));
    EXPECT_EQ(n, -42);

    EXPECT_FALSE(fromString("12abc", n));
    EXPECT_FALSE(fromString("12 34", n));
    EXPECT_FALSE(fromString("2.5", n));
    EXPECT_FALSE(fromString("", n));

    std::string s = "prev";
    EXPECT_TRUE(fromString("  keep spaces  ", s));
    EXPECT_EQ(s, "  keep spaces  ");
    EXPECT_TRUE(fromString("", s));
    EXPECT_EQ(s, "");
}

TEST(CSVSuite, ComplexRFCAndCRLF) {
    const std::string data =
        "1,\"Petrov, \"\"Ivan\"\"\"\r\n"
        "2,\"line 1\nline 2\"\r\n"
        "3,";

    std::istringstream in(data);
    CSVParser<int, std::string> parser(in);
    std::vector<std::tuple<int, std::string>> rows(parser.begin(), parser.end());

    ASSERT_EQ(rows.size(), 3u);
    EXPECT_EQ(rows[0], std::make_tuple(1, std::string("Petrov, \"Ivan\"")));
    EXPECT_EQ(rows[1], std::make_tuple(2, std::string("line 1\nline 2")));
    EXPECT_EQ(rows[2], std::make_tuple(3, std::string("")));
}

TEST(CSVSuite, CustomTypeAndTuplePrinting) {
    std::istringstream in("10,item,3 -7\n");
    CSVParser<int, std::string, Vec2> parser(in);

    auto it = parser.begin();
    ASSERT_NE(it, parser.end());

    std::ostringstream out;
    out << *it << std::tuple<>();
    EXPECT_EQ(out.str(), "(10, item, [3,-7])()");

    std::wostringstream wout;
    wout << std::make_tuple(1, L"ok");
    EXPECT_EQ(wout.str(), L"(1, ok)");
}

TEST(CSVSuite, MultilineSkipAndCustomConfig) {
    const CSVConfig cfg{'|', ';', '\''};
    const std::string data = "'col1|header';'col2'|1;'a;b''c'|2;'ok'";

    std::istringstream in(data);
    CSVParser<int, std::string> parser(in, 1, cfg);
    std::vector<std::tuple<int, std::string>> rows(parser.begin(), parser.end());

    ASSERT_EQ(rows.size(), 2u);
    EXPECT_EQ(rows[0], std::make_tuple(1, std::string("a;b'c")));
    EXPECT_EQ(rows[1], std::make_tuple(2, std::string("ok")));
}

TEST(CSVSuite, LazyStreamingAndEmptyInput) {
    std::istringstream empty("");
    CSVParser<int, std::string> empty_parser(empty);
    EXPECT_EQ(empty_parser.begin(), empty_parser.end());

    std::istringstream in("1,ok\n2,also ok\nnot_an_int,fail\n");
    CSVParser<int, std::string> parser(in);

    auto it = parser.begin();
    auto first = it++;
    EXPECT_EQ(*first, std::make_tuple(1, std::string("ok")));
    EXPECT_EQ(*it, std::make_tuple(2, std::string("also ok")));
    EXPECT_THROW(++it, CSVError);
}

TEST(CSVSuite, AccurateErrorCoordinates) {
    expectCSVErrorAt("header\n1,ok\nbad,row\n", "line 3, column 1:", 1);
    expectCSVErrorAt("1,\"multi\nline\"\nbad,row\n", "line 3, column 1:");
    expectCSVErrorAt("1,ok\nbad,\"multi\nline\"\n", "line 2, column 1:");
    expectCSVErrorAt("1,ok\n2,extra,col\n", "line 2, column 3:");
    expectCSVErrorAt("1,ok\n2,\"unclosed\n", "line 2, column 2:");
}

TEST(CSVSuite, InvalidQuotesThrowWithCoordinates) {
    expectCSVErrorAt("1,ab\"cd\n", "line 1, column 2:");
    expectCSVErrorAt("1,ok\n2,\"ab\"cd\n", "line 2, column 2:");
    expectCSVErrorAt("1,ok\n1\"2,ok\n", "line 2, column 1:");
}

TEST(CSVSuite, CustomRGBType) {
    std::istringstream in("1,red,255 0 0\n2,bad,300 0 0\n");
    CSVParser<int, std::string, RGB> parser(in);

    auto it = parser.begin();
    ASSERT_NE(it, parser.end());

    std::ostringstream out;
    out << *it;
    EXPECT_EQ(out.str(), "(1, red, RGB(255, 0, 0))");

    EXPECT_THROW(++it, CSVError);
}