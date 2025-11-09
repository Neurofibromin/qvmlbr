#include <gtest/gtest.h>

#include "../Concepts.h"
#include "../Fraction.h" //if swapped with the line above it doesn't work??

#include <stdexcept>
#include <sstream>

template <typename T>
class FractionTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

using FractionTypes = ::testing::Types<int, long, long long>;
TYPED_TEST_SUITE(FractionTests, FractionTypes);

TYPED_TEST(FractionTests, DefaultConstructor) {
    Fraction<TypeParam> f;
    EXPECT_EQ(f.numerator, 0);
    EXPECT_EQ(f.denominator, 1);
}

TYPED_TEST(FractionTests, ConstructorWithSingleValue) {
    Fraction<TypeParam> f(5);
    EXPECT_EQ(f.numerator, 5);
    EXPECT_EQ(f.denominator, 1);
}

TYPED_TEST(FractionTests, ConstructorWithTwoValues) {
    Fraction<TypeParam> f(3, 4);
    EXPECT_EQ(f.numerator, 3);
    EXPECT_EQ(f.denominator, 4);
}

TYPED_TEST(FractionTests, MultiplicativeInverse) {
    Fraction<TypeParam> f(2, 3);
    Fraction<TypeParam> inverse = f.multiplicative_inverse();
    EXPECT_EQ(inverse.numerator, 3);
    EXPECT_EQ(inverse.denominator, 2);
}

TYPED_TEST(FractionTests, Simplify) {
    Fraction<TypeParam> f(4, 6);
    f.simplify();
    EXPECT_EQ(f.numerator, 2);
    EXPECT_EQ(f.denominator, 3);
}

TYPED_TEST(FractionTests, Simplified) {
    Fraction<TypeParam> f(4, 6);
    Fraction<TypeParam> simplified = f.simplified();
    EXPECT_EQ(simplified.numerator, 2);
    EXPECT_EQ(simplified.denominator, 3);
    EXPECT_EQ(f.numerator, 2);
    EXPECT_EQ(f.denominator, 3);

    Fraction<TypeParam> f2(5, 6);
    Fraction<TypeParam> simplified2 = f2.simplified();
    EXPECT_EQ(simplified2.numerator, 5);
    EXPECT_EQ(simplified2.denominator, 6);
    EXPECT_EQ(f2.numerator, 5);
    EXPECT_EQ(f2.denominator, 6);

    Fraction<TypeParam> simplifiable = f2;
    simplifiable = simplifiable - f; //it is 3/6
    EXPECT_EQ(simplifiable.numerator, 1);
    EXPECT_EQ(simplifiable.denominator, 6);

    Fraction<TypeParam> half (3,6); //
    Fraction<TypeParam> sixth (1,6);
    half += sixth;
    EXPECT_EQ(half.numerator, 2);
    EXPECT_EQ(half.denominator, 3);
}

TYPED_TEST(FractionTests, Pow) {
    Fraction<TypeParam> f(2, 3);
    Fraction<TypeParam> powered = f.pow(3);
    EXPECT_EQ(powered.numerator, 8);
    EXPECT_EQ(powered.denominator, 27);
}

TYPED_TEST(FractionTests, Addition) {
    Fraction<TypeParam> f1(1, 2);
    Fraction<TypeParam> f2(1, 3);
    Fraction<TypeParam> sum = f1 + f2;
    EXPECT_EQ(sum.numerator, 5);
    EXPECT_EQ(sum.denominator, 6);
}

TYPED_TEST(FractionTests, Subtraction) {
    Fraction<TypeParam> f1(1, 2);
    Fraction<TypeParam> f2(1, 3);
    Fraction<TypeParam> diff = f1 - f2;
    EXPECT_EQ(diff.numerator, 1);
    EXPECT_EQ(diff.denominator, 6);
}

TYPED_TEST(FractionTests, Multiplication) {
    Fraction<TypeParam> f1(1, 2);
    Fraction<TypeParam> f2(2, 3);
    Fraction<TypeParam> product = f1 * f2;
    EXPECT_EQ(product.numerator, 1);
    EXPECT_EQ(product.denominator, 3);
}

TYPED_TEST(FractionTests, Division) {
    Fraction<TypeParam> f1(1, 2);
    Fraction<TypeParam> f2(2, 3);
    Fraction<TypeParam> quotient = f1 / f2;
    EXPECT_EQ(quotient.numerator, 3);
    EXPECT_EQ(quotient.denominator, 4);
}

TYPED_TEST(FractionTests, FriendAddition) {
    Fraction<TypeParam> f(1, 2);
    Fraction<TypeParam> sum = 3 + f;
    EXPECT_EQ(sum.numerator, 7);
    EXPECT_EQ(sum.denominator, 2);
}

TYPED_TEST(FractionTests, FriendSubtraction) {
    Fraction<TypeParam> f(1, 2);
    Fraction<TypeParam> diff = 3 - f;
    EXPECT_EQ(diff.numerator, 5);
    EXPECT_EQ(diff.denominator, 2);
}

TYPED_TEST(FractionTests, FriendMultiplication) {
    Fraction<TypeParam> f(1, 2);
    Fraction<TypeParam> product = 3 * f;
    EXPECT_EQ(product.numerator, 3);
    EXPECT_EQ(product.denominator, 2);
}

TYPED_TEST(FractionTests, FriendDivision) {
    Fraction<TypeParam> f(1, 2);
    Fraction<TypeParam> quotient = 3 / f;
    EXPECT_EQ(quotient.numerator, 6);
    EXPECT_EQ(quotient.denominator, 1);
}

TYPED_TEST(FractionTests, SimplifyWithNegative) {
    Fraction<TypeParam> f(-4, 6);
    f.simplify();
    EXPECT_EQ(f.numerator, -2);
    EXPECT_EQ(f.denominator, 3);

    Fraction<TypeParam> f2(4, -6);
    f2.simplify();
    EXPECT_EQ(f2.numerator, -2);
    EXPECT_EQ(f2.denominator, 3);

    Fraction<TypeParam> f3(-4, -6);
    f3.simplify();
    EXPECT_EQ(f3.numerator, 2);
    EXPECT_EQ(f3.denominator, 3);
}

TYPED_TEST(FractionTests, PowWithZero) {
    Fraction<TypeParam> f(2, 3);
    Fraction<TypeParam> powered = f.pow(0);
    EXPECT_EQ(powered.numerator, 1);
    EXPECT_EQ(powered.denominator, 1);
}