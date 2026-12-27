#include "CircularBuffer.h"

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

namespace {
std::string to_string(const CircularBuffer& cb) {
    std::string s;
    s.reserve(cb.size());
    for (auto ch : cb) {
        s += ch;
    }
    return s;
}
} 

TEST(CircularBufferTest, ConstructionAndCopy) {
    CircularBuffer def;
    EXPECT_TRUE(def.empty());
    EXPECT_TRUE(def.full());
    EXPECT_EQ(def.capacity(), 0);
    EXPECT_EQ(def.reserve(), 0);
    EXPECT_THROW(CircularBuffer(-1), std::invalid_argument);
    EXPECT_THROW(CircularBuffer(-1, 'x'), std::invalid_argument);
    EXPECT_TRUE(CircularBuffer(0).empty());
    EXPECT_TRUE(CircularBuffer(0, 'x').empty());

    CircularBuffer a(4, 'x');
    EXPECT_EQ(to_string(a), "xxxx");
    EXPECT_TRUE(a.full());
    a.push_back('y');

    CircularBuffer b(a), c;
    c = a;
    b[0] = 'z';
    EXPECT_EQ(a[0], 'x');
    EXPECT_EQ(c, a);
    c = c;
    EXPECT_EQ(c, a);
    a.swap(b);
    EXPECT_EQ(a[0], 'z');
    EXPECT_EQ(b[0], 'x');
    EXPECT_NE(a, b);

    CircularBuffer empty_copy(def);
    EXPECT_TRUE(empty_copy.empty());
}

TEST(CircularBufferTest, AccessAndExceptions) {
    CircularBuffer a(3);
    const CircularBuffer& read = a;
    EXPECT_THROW(a.front(), std::out_of_range);
    EXPECT_THROW(a.back(), std::out_of_range);
    EXPECT_THROW(a.at(0), std::out_of_range);
    EXPECT_THROW(read.front(), std::out_of_range);
    EXPECT_THROW(read.back(), std::out_of_range);
    EXPECT_THROW(read.at(0), std::out_of_range);

    a.push_back('a');
    a.push_back('b');
    a.push_back('c');
    EXPECT_EQ(a.front(), 'a');
    EXPECT_EQ(a.back(), 'c');
    EXPECT_EQ(read.front(), 'a');
    EXPECT_EQ(read.back(), 'c');
    a.at(1) = 'B';
    EXPECT_EQ(read.at(1), 'B');
    EXPECT_EQ(read[2], 'c');
    EXPECT_THROW(a.at(-1), std::out_of_range);
    EXPECT_THROW(a.at(3), std::out_of_range);
    EXPECT_THROW(read.at(-1), std::out_of_range);
    EXPECT_THROW(read.at(3), std::out_of_range);
}

TEST(CircularBufferTest, PushPopAndWrap) {
    CircularBuffer zero(0);
    zero.push_back('a');
    zero.push_front('b');
    EXPECT_TRUE(zero.empty());

    CircularBuffer a(3);
    a.push_back('a');
    a.push_back('b');
    a.push_back('c');
    a.push_back('d');
    EXPECT_EQ(to_string(a), "bcd");

    a.push_front('x');
    EXPECT_EQ(to_string(a), "xbc");

    a.pop_front();
    a.pop_back();
    EXPECT_EQ(to_string(a), "b");

    a.push_front('a');
    EXPECT_EQ(to_string(a), "ab");

    a.pop_front();
    a.pop_back();
    EXPECT_TRUE(a.empty());
    EXPECT_THROW(a.pop_front(), std::out_of_range);
    EXPECT_THROW(a.pop_back(), std::out_of_range);

    a.push_back('q');
    a.pop_front();
    EXPECT_TRUE(a.empty());
}

TEST(CircularBufferTest, LinearizeAndRotate) {
    CircularBuffer a(4);
    EXPECT_EQ(a.linearize(), nullptr);
    EXPECT_TRUE(a.is_linearized());
    EXPECT_NO_THROW(a.rotate(0));
    EXPECT_THROW(a.rotate(1), std::out_of_range);

    a.push_back('a');
    a.push_back('b');
    a.push_back('c');
    EXPECT_TRUE(a.is_linearized());
    EXPECT_EQ(a.linearize()[0], 'a');

    a.rotate(0);
    a.rotate(1);
    EXPECT_EQ(to_string(a), "bca");
    EXPECT_THROW(a.rotate(-1), std::out_of_range);
    EXPECT_THROW(a.rotate(3), std::out_of_range);

    a.push_back('d');
    a.push_back('e');
    EXPECT_FALSE(a.is_linearized());
    value_type* raw = a.linearize();
    EXPECT_TRUE(a.is_linearized());
    EXPECT_EQ(std::string(raw, 4), "cade");

    a.rotate(2);
    EXPECT_EQ(to_string(a), "deca");
}

TEST(CircularBufferTest, CapacityAndResize) {
    CircularBuffer a(3);
    a.push_back('a');
    a.push_back('b');
    a.push_back('c');

    EXPECT_THROW(a.set_capacity(-1), std::invalid_argument);
    a.set_capacity(3);
    a.set_capacity(5);
    EXPECT_EQ(a.capacity(), 5);
    EXPECT_EQ(a.reserve(), 2);
    a.set_capacity(2);
    EXPECT_EQ(to_string(a), "ab");
    a.set_capacity(0);
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.capacity(), 0);

    EXPECT_THROW(a.resize(-1), std::invalid_argument);
    a.resize(4, 'z');
    EXPECT_EQ(to_string(a), "zzzz");
    a.resize(2);
    EXPECT_EQ(to_string(a), "zz");
    a.resize(0);
    EXPECT_TRUE(a.empty());

    a.resize(3, 'k');
    a.clear();
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.capacity(), 4);
}

TEST(CircularBufferTest, InsertAndErase) {
    CircularBuffer zero(0);
    zero.insert(0, 'a');
    EXPECT_TRUE(zero.empty());
    EXPECT_THROW(zero.insert(1, 'a'), std::out_of_range);

    CircularBuffer a(4);
    a.insert(0, 'b');
    a.insert(0, 'a');
    a.insert(2, 'd');
    a.insert(2, 'c');
    EXPECT_EQ(to_string(a), "abcd");

    a.insert(1, 'X');
    EXPECT_EQ(to_string(a), "aXbc");
    a.insert(4, 'Y');
    EXPECT_EQ(to_string(a), "XbcY");

    EXPECT_THROW(a.insert(-1, 'z'), std::out_of_range);
    EXPECT_THROW(a.insert(5, 'z'), std::out_of_range);

    EXPECT_THROW(a.erase(-1, 1), std::out_of_range);
    EXPECT_THROW(a.erase(2, 1), std::out_of_range);
    EXPECT_THROW(a.erase(0, 5), std::out_of_range);

    a.erase(1, 1);
    EXPECT_EQ(to_string(a), "XbcY");
    a.erase(1, 3);
    EXPECT_EQ(to_string(a), "XY");
    a.erase(0, 2);
    EXPECT_TRUE(a.empty());
}

TEST(CircularBufferTest, Equality) {
    CircularBuffer a(3), b(5);
    a.push_back('a');
    a.push_back('b');
    b.push_back('a');
    b.push_back('b');
    EXPECT_EQ(a, b);
    EXPECT_FALSE(a != b);

    b.push_back('c');
    EXPECT_NE(a, b);
    EXPECT_FALSE(a == b);
}

TEST(CircularBufferTest, Iterators) {
    CircularBuffer a(3, '0');
    auto it = a.begin();
    *it++ = '1';
    EXPECT_EQ(*it, '0');
    auto& next = ++it;
    EXPECT_EQ(&next, &it);
    *it = '2';
    EXPECT_EQ(++it, a.end());

    const CircularBuffer& read = a;
    CircularBuffer::ConstIterator pos = a.begin();
    EXPECT_EQ(pos, read.begin());
    EXPECT_EQ(*pos++, '1');
    EXPECT_EQ(*pos, '0');
    EXPECT_EQ(*++pos, '2');
    EXPECT_EQ(++pos, read.end());
    EXPECT_EQ(read.cbegin(), read.begin());
    EXPECT_EQ(read.cend(), read.end());
    EXPECT_NE(a.begin(), a.end());
    EXPECT_NE(read.begin(), read.end());
}

TEST(CircularBufferTest, IteratesOverManyElements) {
    const int size = 1'000'003;
    CircularBuffer buf(size, 'a');
    auto it = buf.begin();
    for (int i = 0; i < size; ++i, ++it) {
        ASSERT_NE(it, buf.end());
        *it = static_cast<char>('a' + (i % 26));
    }
    EXPECT_EQ(it, buf.end());

    auto pos = buf.cbegin();
    for (int i = 0; i < size; ++i, ++pos) {
        ASSERT_NE(pos, buf.cend());
        ASSERT_EQ(*pos, static_cast<char>('a' + (i % 26))) << i;
        ASSERT_EQ(buf[i], static_cast<char>('a' + (i % 26))) << i;
    }
    EXPECT_EQ(pos, buf.cend());
}

TEST(CircularBufferTest, IteratorDereferenceOutsideBufferThrows) {
    CircularBuffer buf(50, 'a');
    auto it = buf.begin();
    auto pos = buf.cbegin();
    for (int i = 0; i < 100; ++i, ++it, ++pos) {
        if (i == 49) {
            EXPECT_NO_THROW(*it = 'z');
            EXPECT_EQ(*pos, 'z');
        }
        if (i == 50) {
            EXPECT_EQ(it, buf.end());
            EXPECT_EQ(pos, buf.cend());
            EXPECT_THROW((void)*it, std::out_of_range);
            EXPECT_THROW((void)*pos, std::out_of_range);
        }
    }
    EXPECT_THROW(*it = 'x', std::out_of_range);
    EXPECT_THROW((void)*pos, std::out_of_range);
}

TEST(CircularBufferTest, RangeBasedForLoopModifyAndRead) {
    CircularBuffer buf(50, 'a');
    const char someValue = 'z';

    for (auto& v : buf) {
        v = someValue;
    }

    int count = 0;
    for (auto v : buf) {
        EXPECT_EQ(v, someValue);
        ++count;
    }
    EXPECT_EQ(count, 50);
}