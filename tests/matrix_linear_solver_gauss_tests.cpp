#include <gtest/gtest.h>
#include "../Matrix.h"
#include "../Vector.h"
#include "../Exceptions.h"
#include "../ExampleMatrices.h"
#include "../Import.h"

#include <stdexcept>
#include <sstream>
#include <cmath>

//===========================================
//                  Linear solver
//===========================================

template <typename T>
class LinearSolverGaussTest : public ::testing::Test {};

using LinearSolverGaussTestTypes = ::testing::Types<Fraction<long>, double>;
TYPED_TEST_SUITE(LinearSolverGaussTest, LinearSolverGaussTestTypes);
// not using a macro after all
// #define expectnear_forfractionordouble(x,y)                         \
//     if constexpr (IsFraction<TypeParam>::value){                    \
//         EXPECT_EQ(x,y);                                             \
//     }                                                               \
//     if constexpr (std::is_floating_point_v<TypeParam>){             \
//         EXPECT_NEAR(x,y,0.01);                                      \
//     }

template <typename T>
inline void expectnear_forfractionordouble(const T& x, const T& y, double epsilon = 0.01) {
    if constexpr (IsFraction<T>::value) {
        EXPECT_EQ(x, y);
    } else if constexpr (std::is_floating_point_v<T>) {
        EXPECT_NEAR(static_cast<double>(x), static_cast<double>(y), epsilon);
    }
}

TYPED_TEST(LinearSolverGaussTest, SimpleCase) {
    Vector<TypeParam> data = {2, 1, 1, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {7, 10};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_gauss(b));

    Vector<TypeParam> expected_x(2,0);
    if constexpr (IsFraction<TypeParam>::value) {
        expected_x[0] = TypeParam {11,5};
        expected_x[1] = TypeParam {13,5};
        for (size_t i = 0; i < b.Height(); ++i) {
            auto x = b[i,0];
            EXPECT_EQ(x, expected_x[i]) << "Element at index " << i << " differs.";
        }
    }
    if constexpr (std::is_floating_point_v<TypeParam>) {
        expected_x[0] = TypeParam(2.2);
        expected_x[1] = TypeParam(2.6);
        for (size_t i = 0; i < b.Height(); ++i) {
            auto x = b[i,0];
            EXPECT_NEAR(x, expected_x[i], 0.001) << "Element at index " << i << " differs.";
        }
    }

    ASSERT_EQ(b.Height(), expected_x.len());
}

TYPED_TEST(LinearSolverGaussTest, Example4x4_1) {
    Vector<TypeParam> data = {15, 3, 7, 9, 4, 20, 0, 1, 9, 2, 5, 1, 3, 6, 8, 2};
    Vector<TypeParam> b_vec = {7, 5, 3, 11};
    Matrix<TypeParam> b(b_vec, 4, 1);
    Matrix<TypeParam> b_copy = b;
    Matrix<TypeParam> A(data, 4, 4);

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_gauss(b));

    Vector<TypeParam> expected_x(4,0);
    if constexpr (std::is_same_v<TypeParam, Fraction<long>>) {
        expected_x[0] = Fraction<long>(-4103, 9139);
        expected_x[1] = Fraction<long>(2876, 9139);
        expected_x[2] = Fraction<long>(10801, 9139);
        expected_x[3] = Fraction<long>(4587, 9139);
    } else {
        expected_x[0] = -0.449064449064449064449064449064;
        expected_x[1] = 0.314695262063683115219390524127;
        expected_x[2] = 1.18185797133165554218185797133;
        expected_x[3] = 0.50202429149797571933461090929;
    }

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        expectnear_forfractionordouble(b[i,0], expected_x[i], 0.01);
    }
}

TYPED_TEST(LinearSolverGaussTest, SingularMatrix) {
    Vector<TypeParam> data = {1, 1, 1, 1};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {1, 2};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(A.linear_solver_gauss(b), static_cast<TypeParam>(0));
}

TYPED_TEST(LinearSolverGaussTest, IncompatibleRHSWidth) {
    Vector<TypeParam> data = {1, 2, 3, 4};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {1, 2, 3, 4};
    Matrix<TypeParam> b(b_vec, 2, 2); // Width should be 1

    EXPECT_THROW(A.linear_solver_gauss(b), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(LinearSolverGaussTest, IncompatibleRHSHeight) {
    Vector<TypeParam> data = {1, 2, 3, 4};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {1, 2, 3};
    Matrix<TypeParam> b(b_vec, 3, 1); // Height should match A's height

    EXPECT_THROW(A.linear_solver_gauss(b), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(LinearSolverGaussTest, ZeroSizeMatrix) {
    Matrix<TypeParam> A;
    Vector<TypeParam> b_vec = {1};
    Matrix<TypeParam> b(b_vec, 1, 1);

    EXPECT_THROW(A.linear_solver_gauss(b), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(LinearSolverGaussTest, IdentityMatrix) {
    Vector<TypeParam> data = {1, 0, 0, 1};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {5, 8};
    Vector<TypeParam> b_copy = b_vec;
    Matrix<TypeParam> b(b_vec, 2, 1);

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_gauss(b));
    ASSERT_EQ(b.Height(), b_copy.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        expectnear_forfractionordouble(b[i,0], b_copy[i], 0.0001);
    }
}

TYPED_TEST(LinearSolverGaussTest, DiagonalMatrix) {
    Vector<TypeParam> data = {2, 0, 0, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {6, 12};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_gauss(b));

    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(3);
    expected_x[1] = TypeParam(4);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        expectnear_forfractionordouble(b[i,0], expected_x[i], 0.0001);
    }
}

TYPED_TEST(LinearSolverGaussTest, UpperTriangularMatrix) {
    Vector<TypeParam> data = {2, 1, 0, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {7, 9};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_gauss(b));

    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(2);
    expected_x[1] = TypeParam(3);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        expectnear_forfractionordouble(b[i,0], expected_x[i], 0.0001);
    }
}

TYPED_TEST(LinearSolverGaussTest, LowerTriangularMatrix) {
    Vector<TypeParam> data = {2, 0, 1, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {6, 11};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_gauss(b));

    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(3);
    expected_x[1] = TypeParam(8) / TypeParam(3);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        expectnear_forfractionordouble(b[i,0], expected_x[i], 0.0001);
    }
}

TYPED_TEST(LinearSolverGaussTest, MatrixWithZeroesOnDiagonalButNonSingular) {
    Vector<TypeParam> data = {0, 1, 1, 0};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {5, 8};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_gauss(b));

    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(8);
    expected_x[1] = TypeParam(5);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        expectnear_forfractionordouble(b[i,0], expected_x[i], 0.0001);
    }
}