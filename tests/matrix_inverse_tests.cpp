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
class MatrixInverseTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

using MatrixTypes = ::testing::Types<int, double, char, long, float, Fraction<int>, Fraction<long>>;
TYPED_TEST_SUITE(MatrixInverseTests, MatrixTypes);
//===========================================
//              Inverse
//===========================================

TYPED_TEST(MatrixInverseTests, InverseNoThrow) {
    if constexpr (std::is_same_v<TypeParam, char>) {
        GTEST_SKIP() << "Test skipped since InverseNoThrow is not supported for char.";
    }
    else {
        for (const auto& matrixstring : ExampleSquareMatrices::examplesquarematrixvector) {
            auto imported_matrix = Import<TypeParam>().ImportMatrixFromString(matrixstring);
            if (imported_matrix.has_value()) {
                // std::cout << "Type: " << typeid(TypeParam).name() << std::endl;
                Matrix<TypeParam> a = imported_matrix.value();
                if (a.Determinant() != 0)
                    EXPECT_NO_THROW(a.Inverse());
                else
                    EXPECT_THROW(a.Inverse(), MatrixException::SingularMatrix);
            } else {
                throw std::runtime_error("Could not parse matrix string");
            }
        }
    }
}

TYPED_TEST(MatrixInverseTests, InverseFraction) {
    Vector<TypeParam> fourvec {15, 3, 7, 9, 4, 20, 0, 1,9,2,5,1,3,6,8,2};
    Matrix fourmatr {fourvec, 4, 4};
    Vector<TypeParam> threevec {1,3,5,7,9,2,10,5,8};
    Matrix threemart {threevec, 3, 3};
    Matrix<TypeParam> fourexpected (4,4);
    Matrix<TypeParam> threeexpected (3,3);
    if constexpr (std::is_floating_point_v<TypeParam>) {
        fourexpected[0,0] = TypeParam{0.00284495};
        fourexpected[0,1] = TypeParam{0.0115986};
        fourexpected[0,2] = TypeParam{0.128898};
        fourexpected[0,3] = TypeParam{-0.0830507};
        fourexpected[1,0] = TypeParam{-0.00711238};
        fourexpected[1,1] = TypeParam{0.0479265};
        fourexpected[1,2] = TypeParam{-0.014553};
        fourexpected[1,3] = TypeParam{0.015319};
        fourexpected[2,0] = TypeParam{-0.0284495};
        fourexpected[2,1] = TypeParam{-0.0390634};
        fourexpected[2,2] = TypeParam{0.018711};
        fourexpected[2,3] = TypeParam{0.138199};
        fourexpected[3,0] = TypeParam{0.130868};
        fourexpected[3,1] = TypeParam{-0.00492395};
        fourexpected[3,2] = TypeParam{-0.224532};
        fourexpected[3,3] = TypeParam{0.0258234};

        threeexpected[0,0] = TypeParam{-0.193146};
        threeexpected[0,1] = TypeParam{-0.00311526};
        threeexpected[0,2] = TypeParam{0.121495};
        threeexpected[1,0] = TypeParam{0.11215};
        threeexpected[1,1] = TypeParam{0.130841};
        threeexpected[1,2] = TypeParam{-0.102804};
        threeexpected[2,0] = TypeParam{0.17134};
        threeexpected[2,1] = TypeParam{-0.0778816};
        threeexpected[2,2] = TypeParam{0.0373832};
        // EXPECT_EQ(fourmatr.Inverse(), fourexpected);
        // EXPECT_EQ(threemart.Inverse(), threeexpected);
        auto in = fourmatr.Inverse();
        auto inb = threemart.Inverse();
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                auto a = fourexpected[i, j];
                auto b = in[i, j];
                EXPECT_NEAR(a, b, 0.01);
            }
        }
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                auto a = threeexpected[i, j];
                auto b = inb[i, j];
                EXPECT_NEAR(a, b, 0.01);
            }
        }
    }
    if constexpr (IsFraction<TypeParam>::value) {
        fourexpected[0,0] = TypeParam{2,703};
        fourexpected[0,1] = TypeParam{106,9139};
        fourexpected[0,2] = TypeParam{62,481};
        fourexpected[0,3] = TypeParam{-759,9139};
        fourexpected[1,0] = TypeParam{-5,703};
        fourexpected[1,1] = TypeParam{438,9139};
        fourexpected[1,2] = TypeParam{-7,481};
        fourexpected[1,3] = TypeParam{140,9139};
        fourexpected[2,0] = TypeParam{-20,703};
        fourexpected[2,1] = TypeParam{-357,9139};
        fourexpected[2,2] = TypeParam{9,481};
        fourexpected[2,3] = TypeParam{1263,9139};
        fourexpected[3,0] = TypeParam{92,703};
        fourexpected[3,1] = TypeParam{-45,9139};
        fourexpected[3,2] = TypeParam{-108,481};
        fourexpected[3,3] = TypeParam{236,9139};

        threeexpected[0,0] = TypeParam{-62,321};
        threeexpected[0,1] = TypeParam{-1,321};
        threeexpected[0,2] = TypeParam{13,107};
        threeexpected[1,0] = TypeParam{12,107};
        threeexpected[1,1] = TypeParam{14,107};
        threeexpected[1,2] = TypeParam{-11,107};
        threeexpected[2,0] = TypeParam{55,321};
        threeexpected[2,1] = TypeParam{-25,321};
        threeexpected[2,2] = TypeParam{4,107};
        auto in = fourmatr.Inverse();
        auto inb = threemart.Inverse();
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                auto a = fourexpected[i, j];
                auto b = in[i, j];
                EXPECT_EQ(a, b);
            }
        }
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                auto a = threeexpected[i, j];
                auto b = inb[i, j];
                EXPECT_EQ(a, b);
            }
        }
    }
    if constexpr (std::is_integral_v<TypeParam>) {
        GTEST_SKIP() << "Test skipped since InverseFraction is not supported for integrals.";
    }
}

TYPED_TEST(MatrixInverseTests, InverseBareiss) {
    using T = TypeParam;
    if constexpr (std::is_same_v<T, char>) {
        GTEST_SKIP() << "Test skipped since Determinant is not supported for char.";
    } else if constexpr (std::is_integral_v<T>) {
        Vector<TypeParam> fourvec {15, 3, 7, 9, 4, 20, 0, 1,9,2,5,1,3,6,8,2};
        Matrix fourmatr {fourvec, 4, 4};
        Vector<TypeParam> threevec {1,3,5,7,9,2,10,5,8};
        Matrix threemart {threevec, 3, 3};
        auto retpair1 = fourmatr.inverse_bareiss();
        Matrix<TypeParam> expectedfour(4,4);
        expectedfour[0,0] = 26;
        expectedfour[0,1] = 106;
        expectedfour[0,2] = 1178;
        expectedfour[0,3] = -759;
        expectedfour[1,0] = -65;
        expectedfour[1,1] = 438;
        expectedfour[1,2] = -133;
        expectedfour[1,3] = 140;
        expectedfour[2,0] = -260;
        expectedfour[2,1] = -357;
        expectedfour[2,2] = 171;
        expectedfour[2,3] = 1263;
        expectedfour[3,0] = 1196;
        expectedfour[3,1] = -45;
        expectedfour[3,2] = -2052;
        expectedfour[3,3] = 236;
        auto retpair2 = threemart.inverse_bareiss();
        const auto& mm = retpair2.second();
        T element00 = mm[0, 0];
        T element01 = mm[0, 1];
        T element02 = mm[0, 2];
        T element10 = mm[1, 0];
        T element11 = mm[1, 1];
        T element12 = mm[1, 2];
        T element20 = mm[2, 0];
        T element21 = mm[2, 1];
        T element22 = mm[2, 2];
        ASSERT_EQ(retpair2.first(), -321);
        ASSERT_EQ(element00, 62);
        ASSERT_EQ(element01, 1);
        ASSERT_EQ(element02, -39);
        ASSERT_EQ(element10, -36);
        ASSERT_EQ(element11, -42);
        ASSERT_EQ(element12, 33);
        ASSERT_EQ(element20, -55);
        ASSERT_EQ(element21, 25);
        ASSERT_EQ(element22, -12);
        ASSERT_EQ(retpair1.first(), 9139);
        ASSERT_EQ(retpair1.second(), expectedfour);
    } else {
        GTEST_SKIP() << "Test skipped since TypeParam is a floating point or Fraction type.";
    }
}

TYPED_TEST(MatrixInverseTests, InverseRandom) {
    using T = TypeParam;
    if constexpr (std::is_same_v<T, char>) {
        GTEST_SKIP() << "Test skipped since InverseRandom is not supported for char.";
    }
    const std::size_t inverse_matrix_repetition_count = 2000;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1, 4); //max matrix size for int, Fraction<int>, and float.
    std::uniform_int_distribution<> long_distrib(1, 10); //max matrix size for long, Fraction<long>, and double.

    if constexpr (std::is_floating_point_v<T>) {
        for (std::size_t i = 0; i < inverse_matrix_repetition_count; ) {
            std::size_t a;
            if constexpr (std::is_same_v<T, float>) {
                a = distrib(gen);
            }
            if constexpr (std::is_same_v<T, double>) {
                a = long_distrib(gen);
            }
            Matrix<T> data = Matrix<T>::GetRandomMatrix(a,a, 3);
            Matrix<T> testing;

            try {
                testing = data.Inverse();
            } catch (MatrixException::SingularMatrix& ex) {
                continue;
            }/*
            catch (MatrixException::IncompatibleMatrixSize& ex) {
                continue;
            }
            catch (MatrixException::NotSquareMatrix& ex) {
                continue;
            }*/
            Matrix<T> product = testing * data;
            Matrix<T> identity = Matrix<T>::GetIdentityMatrix(a);
            for (std::size_t rowindex = 0; rowindex < product.Height(); ++rowindex) {
                for (std::size_t j = 0; j < product.Width(); ++j) {
                    auto left = product[rowindex,j];
                    auto right = identity[rowindex,j];
                    EXPECT_NEAR(left, right, 0.02); //as more and more matrices tested should be higher epsilon (numeric instability)
                }
            }
            ++i;
        }
    }
    if constexpr (std::is_integral_v<T>) {
        for (std::size_t i = 0; i < inverse_matrix_repetition_count; ) {
            std::size_t a;
            if constexpr (std::is_same_v<T, int>) {
                a = distrib(gen);
            }
            if constexpr (std::is_same_v<T, long>) {
                a = long_distrib(gen);
            }
            Matrix<T> data = Matrix<T>::GetRandomMatrix(a,a, 3);
            Matrix<T> testing;
            Pair<T, Matrix<TypeParam>> result;
            try {
                result = data.Inverse();
            } catch (MatrixException::SingularMatrix& ex) {
                continue;
            }/*
            catch (MatrixException::IncompatibleMatrixSize& ex) {
                continue;
            }
            catch (MatrixException::NotSquareMatrix& ex) {
                continue;
            }*/
            testing = result.second();
            T denom = result.first();
            Matrix<T> product = testing * data;
            for (std::size_t rowindex = 0; rowindex < product.Height(); ++rowindex) {
                auto matrixelement = product[rowindex,rowindex];
                ASSERT_EQ(matrixelement%denom, 0);
                product[rowindex,rowindex] = matrixelement/denom;
            }
            Matrix<T> identity = Matrix<T>::GetIdentityMatrix(a);
            ASSERT_EQ(product, identity);
            ++i;
        }
    }
    if constexpr (IsFraction<T>::value) {
        for (std::size_t i = 0; i < inverse_matrix_repetition_count; ) {
            std::size_t a;
            if constexpr (std::is_same_v<T, Fraction<int>>) {
                a = distrib(gen);
            }
            if constexpr (std::is_same_v<T, Fraction<long>>) {
                a = long_distrib(gen);
            }
            Matrix<T> data = Matrix<T>::GetRandomMatrix(a,a, 3);
            Matrix<T> testing;

            try {
                testing = data.Inverse();
            } catch (MatrixException::SingularMatrix& ex) {
                continue;
            }/*
            catch (MatrixException::IncompatibleMatrixSize& ex) {
                continue;
            }
            catch (MatrixException::NotSquareMatrix& ex) {
                continue;
            }*/
            Matrix<T> product = testing * data;
            Matrix<T> identity = Matrix<T>::GetIdentityMatrix(a);
            ASSERT_EQ(product, identity);
            ++i;
        }
    }
}