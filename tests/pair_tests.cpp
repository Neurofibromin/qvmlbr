#include <gtest/gtest.h>
#include "../Pair.h"
#include "../Exceptions.h"
#include <stdexcept>
#include <sstream>

TEST(PairTest, DefaultConstructor) {
    Pair<int, double> p;
}

TEST(PairTest, ConstructorInitialization) {
    Pair<int, double> p(10, 3.14);
    EXPECT_EQ(p.first(), 10);
    EXPECT_DOUBLE_EQ(p.second(), 3.14);
}

TEST(PairTest, MoveConstructor) {
    std::string str1 = "hello";
    std::string str2 = "world";
    Pair<std::string, std::string> p1(std::move(str1), std::move(str2));

    EXPECT_EQ(p1.first(), "hello");
    EXPECT_EQ(p1.second(), "world");
}

TEST(PairTest, CopyConstructor) {
    Pair<int, std::string> p1(42, "test");
    Pair<int, std::string> p2 = p1;

    EXPECT_EQ(p2.first(), 42);
    EXPECT_EQ(p2.second(), "test");
}

TEST(PairTest, CopyAssignment) {
    Pair<int, std::string> p1(100, "copy");
    Pair<int, std::string> p2 = p1;

    EXPECT_EQ(p2.first(), 100);
    EXPECT_EQ(p2.second(), "copy");
}

TEST(PairTest, CopyReallyCopies) {
    Pair<int, std::string> p1(100, "copy");
    Pair<int, std::string> p2 = p1;
    EXPECT_EQ(p2.first(), 100);
    EXPECT_EQ(p2.second(), "copy");
    p2.first() = 20;
    EXPECT_EQ(p2.first(), 20);
    EXPECT_EQ(p1.first(), 100);
}

TEST(PairTest, MoveAssignment) {
    std::string str1 = "move1";
    std::string str2 = "move2";
    Pair<std::string, std::string> p1(str1, str2);
    Pair<std::string, std::string> p2 = std::move(p1);

    EXPECT_EQ(p2.first(), "move1");
    EXPECT_EQ(p2.second(), "move2");
}

TEST(PairTest, Accessors) {
    Pair<int, std::string> p(5, "accessor");
    EXPECT_EQ(p.first(), 5);
    EXPECT_EQ(p.second(), "accessor");

    p.first() = 10;
    p.second() = "modified";

    EXPECT_EQ(p.first(), 10);
    EXPECT_EQ(p.second(), "modified");

    const Pair<int, std::string> const_p(20, "const");
    EXPECT_EQ(const_p.first(), 20);
    EXPECT_EQ(const_p.second(), "const");
}

TEST(PairTest, SpaceshipOperator) {
    Pair<int, int> p1(1, 2);
    Pair<int, int> p2(1, 3);
    Pair<int, int> p3(2, 2);
    Pair<int, int> p4(1, 2);

    EXPECT_LT(p1, p2);
    EXPECT_LT(p1, p3);
    EXPECT_GT(p3, p2);
    EXPECT_EQ(p1, p4);
    EXPECT_LE(p1, p4);
    EXPECT_GE(p1, p4);
}

TEST(PairTest, DeductionGuide) {
    Pair p(10, 3.14);
    EXPECT_EQ(p.first(), 10);
    EXPECT_DOUBLE_EQ(p.second(), 3.14);
    static_assert(std::is_same_v<decltype(p), Pair<int, double>>);
}