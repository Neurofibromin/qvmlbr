#include <gtest/gtest.h>
#include "../Matrix.h"
#include "../Vector.h"
#include "../Exceptions.h"
#include "../ExampleMatrices.h"
#include "../Import.h"

#include <stdexcept>
#include <sstream>
#include <cmath>


template <typename T>
class MatrixDeterminantAndRankTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

using MatrixTypes = ::testing::Types<int, double, char, long, float, Fraction<int>, Fraction<long>>;
TYPED_TEST_SUITE(MatrixDeterminantAndRankTests, MatrixTypes);

//==========================
//      Determinant and rank
//==========================

TYPED_TEST(MatrixDeterminantAndRankTests, Determinant) {
    using T = TypeParam;
    if constexpr (std::is_same_v<T, char>) {
        GTEST_SKIP() << "Test skipped since Determinant is not supported for char.";
    }
    else {
        Vector<T> data {1, 3, 5, 7, 9, 2, 10, 5, 8};
        Matrix<T> testing {data, 3, 3};
        ASSERT_EQ(testing.Determinant(), -321);
    }
}

TYPED_TEST(MatrixDeterminantAndRankTests, DeterminantOfZeroMatrix) {
    Matrix<TypeParam> matrix(3, 3);
    matrix.fill();
    EXPECT_EQ(0, matrix.Determinant());
}

TYPED_TEST(MatrixDeterminantAndRankTests, DeterminantOfIdentityMatrix) {
    for (int i = 1; i < 15; ++i) {
        Matrix<TypeParam> matrix = Matrix<TypeParam>::GetIdentityMatrix(i);
        EXPECT_EQ(1, matrix.Determinant());
    }
}

TYPED_TEST(MatrixDeterminantAndRankTests, DeterminantOfNaturalMatrix) {
    Vector<TypeParam> data2(4,0);
    std::iota(data2.begin(), data2.end(), 1);
    Matrix<TypeParam> matrix2(data2, 2, 2);
    EXPECT_EQ(-2, matrix2.Determinant());

    Vector<TypeParam> data3(9,0);
    std::iota(data3.begin(), data3.end(), 1);
    Matrix<TypeParam> matrix3(data3, 3, 3);
    EXPECT_EQ(0, matrix3.Determinant());

    Vector<TypeParam> data4(16,0);
    std::iota(data4.begin(), data4.end(), 1);
    Matrix<TypeParam> matrix4(data4, 4, 4);
    EXPECT_EQ(0, matrix4.Determinant());
}

TYPED_TEST(MatrixDeterminantAndRankTests, DeterminantOfMatrixWithZeroRow) {
    {
        Vector<TypeParam> data = {1, 2, 3, 0, 0, 0, 0, 0, 0};
        Matrix<TypeParam> matrix(data, 3, 3);
        EXPECT_EQ(0, matrix.Determinant());
    }
    {
        Vector<TypeParam> data = {1, 2, 3, 0, 0, 0, 4, 5, 6};
        Matrix<TypeParam> matrix(data, 3, 3);
        EXPECT_EQ(0, matrix.Determinant());
    }
    {
        Vector<TypeParam> data = {0, 0, 0, 1, 2, 3, 4, 5, 6};
        Matrix<TypeParam> matrix(data, 3, 3);
        EXPECT_EQ(0, matrix.Determinant());
    }
}

TYPED_TEST(MatrixDeterminantAndRankTests, DeterminantOfNonSquareMatrix) {
    Vector<TypeParam> data = {1, 2, 3, 4, 5, 6, 7, 8};
    Matrix<TypeParam> matrix(data, 2, 4);
    EXPECT_THROW(matrix.Determinant(), MatrixException::NotSquareMatrix);
}

TYPED_TEST(MatrixDeterminantAndRankTests, DeterminantOfExampleMatrices) {
    if constexpr (std::is_same_v<TypeParam, char> || std::is_same_v<TypeParam, int> || std::is_same_v<TypeParam, Fraction<int>> || std::is_same_v<TypeParam, float>) {
        GTEST_SKIP() << "Test skipped because of overflow.";
    }
    Matrix<TypeParam> a = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::a).value();
    if constexpr (std::is_same_v<TypeParam, Fraction<long>> || std::is_same_v<TypeParam, Fraction<int>>)
        EXPECT_EQ(static_cast<TypeParam>(-25339472), a.Determinant());
    else
        EXPECT_NEAR(static_cast<TypeParam>(-25339472), a.Determinant(), 0.01);
    Matrix<TypeParam> b = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::b).value();
    if constexpr (std::is_same_v<TypeParam, Fraction<long>> || std::is_same_v<TypeParam, Fraction<int>>)
        EXPECT_EQ(static_cast<TypeParam>(62215), b.Determinant());
    else
        EXPECT_NEAR(static_cast<TypeParam>(62215), b.Determinant(), 0.01);
    if constexpr (std::is_same_v<TypeParam, Fraction<long>> ) {
        Matrix<TypeParam> c = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::c).value();
        // TypeParam cdet{93943823182748030,18690519}; precise, but overflow
        TypeParam cdet{5026282212,1}; //value
        EXPECT_EQ(cdet, c.Determinant());
    }
    Matrix<TypeParam> d = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::d).value();
    EXPECT_EQ(static_cast<TypeParam>(-11139), d.Determinant());
    Matrix<TypeParam> e = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::e).value();
    EXPECT_EQ(static_cast<TypeParam>(14), e.Determinant());
    Matrix<TypeParam> f = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::f).value();
    if constexpr (std::is_same_v<TypeParam, Fraction<long>> || std::is_same_v<TypeParam, Fraction<int>>)
        EXPECT_EQ(static_cast<TypeParam>(-62796), f.Determinant());
    else
        EXPECT_NEAR(static_cast<TypeParam>(-62796), f.Determinant(), 0.01);
    Matrix<TypeParam> g = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::g).value();
    EXPECT_EQ(static_cast<TypeParam>(0), g.Determinant());
}

TYPED_TEST(MatrixDeterminantAndRankTests, RankOfZeroMatrix) {
    Matrix<TypeParam> matrix(3, 3);
    matrix.fill();
    EXPECT_EQ(0, matrix.Rank());
}

TYPED_TEST(MatrixDeterminantAndRankTests, RankOfIdentityMatrix) {
    for (int i = 1; i < 15; ++i) {
        Matrix<TypeParam> matrix = Matrix<TypeParam>::GetIdentityMatrix(i);
        EXPECT_EQ(i, matrix.Rank());
    }
}

TYPED_TEST(MatrixDeterminantAndRankTests, RankOfNaturalMatrix) {
    Vector<TypeParam> data2(4,0);
    std::iota(data2.begin(), data2.end(), 1);
    Matrix<TypeParam> matrix2(data2, 2, 2);
    EXPECT_EQ(2, matrix2.Rank());

    Vector<TypeParam> data3(9,0);
    std::iota(data3.begin(), data3.end(), 1);
    Matrix<TypeParam> matrix3(data3, 3, 3);
    EXPECT_EQ(2, matrix3.Rank());

    Vector<TypeParam> data4(16,0);
    std::iota(data4.begin(), data4.end(), 1);
    Matrix<TypeParam> matrix4(data4, 4, 4);
    EXPECT_EQ(2, matrix4.Rank());
}

TYPED_TEST(MatrixDeterminantAndRankTests, RankOfMatrixWithZeroRow) {
    {
        Vector<TypeParam> data = {1, 2, 3, 0, 0, 0, 0, 0, 0};
        Matrix<TypeParam> matrix(data, 3, 3);
        EXPECT_EQ(1, matrix.Rank());
    }
    {
        Vector<TypeParam> data = {1, 2, 3, 0, 0, 0, 4, 5, 6};
        Matrix<TypeParam> matrix(data, 3, 3);
        EXPECT_EQ(2, matrix.Rank());
    }
    {
        Vector<TypeParam> data = {0, 0, 0, 1, 2, 3, 4, 5, 6};
        Matrix<TypeParam> matrix(data, 3, 3);
        EXPECT_EQ(2, matrix.Rank());
    }
}

TYPED_TEST(MatrixDeterminantAndRankTests, RankOfNonSquareMatrix) {
    Vector<TypeParam> data;
    if constexpr (std::is_same_v<TypeParam, int> || std::is_same_v<TypeParam, long>){
        data = {1, 2, 3, 4, 5, 6, 7, 8};
    } else if constexpr (std::is_same_v<TypeParam, float> || std::is_same_v<TypeParam, double>) {
        data = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
    } else {
        data = {1, 2, 3, 4, 5, 6, 7, 8};
    }
    Matrix<TypeParam> matrix(data, 2, 4);
    EXPECT_EQ(2, matrix.Rank());
}

TYPED_TEST(MatrixDeterminantAndRankTests, RankOfExampleMatrices) {
    if constexpr (std::is_same_v<TypeParam, char> || std::is_same_v<TypeParam, int> || std::is_same_v<TypeParam, Fraction<int>>) {
        GTEST_SKIP() << "Test skipped because it would overflow.";
    }
    Matrix<TypeParam> a = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::a).value();
    EXPECT_EQ(5, a.Rank());
    Matrix<TypeParam> b = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::b).value();
    EXPECT_EQ(10, b.Rank());
    Matrix<TypeParam> c = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::c).value();
    EXPECT_EQ(9, c.Rank());
    Matrix<TypeParam> d = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::d).value();
    EXPECT_EQ(3, d.Rank());
    Matrix<TypeParam> e = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::e).value();
    EXPECT_EQ(9, e.Rank());
    Matrix<TypeParam> f = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::f).value();
    EXPECT_EQ(5, f.Rank());
    Matrix<TypeParam> g = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::g).value();
    EXPECT_EQ(7, g.Rank());
    Matrix<TypeParam> h = Import<TypeParam>().ImportMatrixFromString(ExampleMatrices::h).value();
    EXPECT_EQ(8, h.Rank());
}

TYPED_TEST(MatrixDeterminantAndRankTests, RankAfterRowEchelonForm) {
    Vector<TypeParam> data = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    Matrix<TypeParam> matrix(data, 3, 3);
    bool singular;
    matrix.row_echelon_form(singular);
    EXPECT_EQ(2, matrix.Rank());
}