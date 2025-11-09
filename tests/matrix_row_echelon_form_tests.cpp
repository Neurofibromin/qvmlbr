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
class MatrixGaussRowEchelonFormTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};
using MatrixGaussTypes = ::testing::Types<double, char, float, Fraction<int>, Fraction<long>>;
TYPED_TEST_SUITE(MatrixGaussRowEchelonFormTests, MatrixGaussTypes);


template <typename T>
class MatrixBareissRowEchelonFormTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};
using MatrixBareissTypes = ::testing::Types<int, long>;
TYPED_TEST_SUITE(MatrixBareissRowEchelonFormTests, MatrixBareissTypes);

//====================================================
//          Row echelon Gauss
//====================================================

TYPED_TEST(MatrixGaussRowEchelonFormTests, RowEchelonFormExample) {
    if constexpr (std::is_same_v<TypeParam, char>) {
        GTEST_SKIP() << "Test skipped since RowEchelonFormExample is not supported for char.";
    }
    Vector<TypeParam> data {15, 3, 7, 9, 4, 20, 0, 1, 9, 2, 5, 1, 3, 6, 8, 2};
    Matrix<TypeParam> testing(data, 4, 4);
    bool singular;
    bool sign = testing.row_echelon_form(singular);

    Matrix<TypeParam> expected(4, 4);
    if constexpr (IsFraction<TypeParam>::value) {
        expected[0, 0] = TypeParam(15, 1);
        expected[0, 1] = TypeParam(3, 1);
        expected[0, 2] = TypeParam(7, 1);
        expected[0, 3] = TypeParam(9, 1);
        expected[1, 0] = TypeParam(0, 1);
        expected[1, 1] = TypeParam(96, 5);
        expected[1, 2] = TypeParam(-28, 15);
        expected[1, 3] = TypeParam(-7, 5);
        expected[2, 0] = TypeParam(0, 1);
        expected[2, 1] = TypeParam(0, 1);
        expected[2, 2] = TypeParam(59, 72);
        expected[2, 3] = TypeParam(-421, 96);
        expected[3, 0] = TypeParam(0, 1);
        expected[3, 1] = TypeParam(0, 1);
        expected[3, 2] = TypeParam(0, 1);
        expected[3, 3] = TypeParam(9139, 236);
    }
    if constexpr (std::is_floating_point_v<TypeParam>) {
        expected[0, 0] = 15;
        expected[0, 1] = 3;
        expected[0, 2] = 7;
        expected[0, 3] = 9;
        expected[1, 0] = 0;
        expected[1, 1] = 19.2;
        expected[1, 2] = -1.86667;
        expected[1, 3] = -1.4;
        expected[2, 0] = 0;
        expected[2, 1] = 0;
        expected[2, 2] = 0.819444;
        expected[2, 3] = -4.38542;
        expected[3, 0] = 0;
        expected[3, 1] = 0;
        expected[3, 2] = 0;
        expected[3, 3] = 38.7246;
    }

    ASSERT_EQ(testing.Height(), expected.Height());
    ASSERT_EQ(testing.Width(), expected.Width());
    for (size_t i = 0; i < testing.Height(); ++i) {
        for (size_t j = 0; j < testing.Width(); ++j) {
            auto a = testing[i, j];
            auto b = expected[i, j];
            if constexpr (std::is_floating_point_v<TypeParam>) {
                EXPECT_NEAR(a,b, 0.01) << "Matrices differ at (" << i << ", " << j << ")";
            }
            else {
                EXPECT_EQ(a,b) << "Matrices differ at (" << i << ", " << j << ")";
            }

        }
    }
}

TYPED_TEST(MatrixGaussRowEchelonFormTests, RowEchelonFormSingular) {
    Vector<TypeParam> data {1, 2, 3, 2, 4, 6, 7, 8, 9};
    Matrix<TypeParam> testing(data, 3, 3);
    bool singular;
    testing.row_echelon_form(singular);
    EXPECT_TRUE(singular);
}

TYPED_TEST(MatrixGaussRowEchelonFormTests, RowEchelonFormNonSingular) {
    Vector<TypeParam> data {1, 0, 0, 0, 1, 0, 0, 0, 1};
    Matrix<TypeParam> testing(data, 3, 3);
    bool singular;
    testing.row_echelon_form(singular);
    EXPECT_FALSE(singular);
}

//====================================================
//          Row echelon Bareiss
//====================================================

TYPED_TEST(MatrixBareissRowEchelonFormTests, RowEchelonFormExample) {
    Vector<TypeParam> data {15, 3, 7, 9, 4, 20, 0, 1, 9, 2, 5, 1, 3, 6, 8, 2};
    Matrix<TypeParam> testing(data, 4, 4);
    bool singular;
    bool sign = testing.row_echelon_form(singular);
    Matrix<TypeParam> expected(4, 4);
    expected[0, 0] = static_cast<TypeParam>(15);
    expected[0, 1] = static_cast<TypeParam>(3);
    expected[0, 2] = static_cast<TypeParam>(7);
    expected[0, 3] = static_cast<TypeParam>(9);
    expected[1, 0] = static_cast<TypeParam>(0);
    expected[1, 1] = static_cast<TypeParam>(288);
    expected[1, 2] = static_cast<TypeParam>(-28);
    expected[1, 3] = static_cast<TypeParam>(-21);
    expected[2, 0] = static_cast<TypeParam>(0);
    expected[2, 1] = static_cast<TypeParam>(0);
    expected[2, 2] = static_cast<TypeParam>(236);
    expected[2, 3] = static_cast<TypeParam>(-1263);
    expected[3, 0] = static_cast<TypeParam>(0);
    expected[3, 1] = static_cast<TypeParam>(0);
    expected[3, 2] = static_cast<TypeParam>(0);
    expected[3, 3] = static_cast<TypeParam>(9139);
    ASSERT_EQ(testing.Height(), expected.Height());
    ASSERT_EQ(testing.Width(), expected.Width());
    for (size_t i = 0; i < testing.Height(); ++i) {
        for (size_t j = 0; j < testing.Width(); ++j) {
            auto a = testing[i, j];
            auto b = expected[i, j];
            EXPECT_EQ(a,b) << "Matrices differ at (" << i << ", " << j << ")";
        }
    }
}

TYPED_TEST(MatrixBareissRowEchelonFormTests, RowEchelonBareiss) {
    using T = TypeParam;
    if constexpr (std::is_same_v<T, char>) {
        GTEST_SKIP() << "Test skipped since RowEchelonBareiss is not supported for char.";
    } else if constexpr (std::is_floating_point_v<T>) {
        GTEST_SKIP() << "Test skipped since RowEchelonBareiss is not supported for floating point types.";
    }
    else {
        Vector<T> data {1, 3, 5, 7, 9, 2, 10, 5, 8};
        Matrix<T> testing {data, 3, 3};
        auto mm = testing;
        bool issingular;
        bool inversecount = mm.row_echelon_bareiss(issingular);
        ASSERT_FALSE(issingular);
        ASSERT_EQ(inversecount, true);
        T element00 = mm[0, 0];
        T element01 = mm[0, 1];
        T element02 = mm[0, 2];
        T element10 = mm[1, 0];
        T element11 = mm[1, 1];
        T element12 = mm[1, 2];
        T element20 = mm[2, 0];
        T element21 = mm[2, 1];
        T element22 = mm[2, 2];
        ASSERT_EQ(element00, 1);
        ASSERT_EQ(element01, 3);
        ASSERT_EQ(element02, 5);
        ASSERT_EQ(element10, 0);
        ASSERT_EQ(element11, -12);
        ASSERT_EQ(element12, -33);
        ASSERT_EQ(element20, 0);
        ASSERT_EQ(element21, 0);
        ASSERT_EQ(element22, -321);
    }
}

TYPED_TEST(MatrixBareissRowEchelonFormTests, RowEchelonFormSingular) {
    Vector<TypeParam> data {1, 2, 3, 2, 4, 6, 7, 8, 9};
    Matrix<TypeParam> testing(data, 3, 3);
    bool singular;
    testing.row_echelon_form(singular);
    EXPECT_TRUE(singular);
}

TYPED_TEST(MatrixBareissRowEchelonFormTests, RowEchelonFormNonSingular) {
    Vector<TypeParam> data {1, 0, 0, 0, 1, 0, 0, 0, 1};
    Matrix<TypeParam> testing(data, 3, 3);
    bool singular;
    testing.row_echelon_form(singular);
    EXPECT_FALSE(singular);
}

//====================================================
//          Reduced Row echelon Gauss
//====================================================

TYPED_TEST(MatrixGaussRowEchelonFormTests, ReducedRowEchelonGaussNoThrow) {
    if constexpr (std::is_integral_v<TypeParam>)
        GTEST_SKIP() << "Test skipped since ReducedRowEchelonGauss is not supported for integrals.";
    else {
        for (const auto& matrixstring : ExampleSquareMatrices::examplesquarematrixvector) {
            auto imported_matrix = Import<TypeParam>().ImportMatrixFromString(matrixstring);
            if (imported_matrix.has_value()) {
                // std::cout << "Type: " << typeid(TypeParam).name() << std::endl;
                Matrix<TypeParam> a = imported_matrix.value();
                EXPECT_NO_THROW(a.reduced_row_echelon_gaussian());
            } else {
                throw std::runtime_error("Could not parse matrix string");
            }
        }
    }
}

//====================================================
//          Reduced Row echelon Bareiss
//====================================================

TYPED_TEST(MatrixBareissRowEchelonFormTests, ReducedRowEchelonBareissNoThrow) {
    if constexpr ((!std::is_integral_v<TypeParam>) || std::is_same_v<TypeParam, char>)
        GTEST_SKIP() << "Test skipped since ReducedRowEchelonBareiss is not supported for floating point and fraction.";
    for (const auto& matrixstring : ExampleSquareMatrices::examplesquarematrixvector) {
        auto imported_matrix = Import<TypeParam>().ImportMatrixFromString(matrixstring);
        if (imported_matrix.has_value()) {
            // std::cout << "Type: " << typeid(TypeParam).name() << std::endl;
            Matrix<TypeParam> a = imported_matrix.value();
            EXPECT_NO_THROW(a.reduced_row_echelon_bareiss());
        } else {
            throw std::runtime_error("Could not parse matrix string");
        }
    }
}
