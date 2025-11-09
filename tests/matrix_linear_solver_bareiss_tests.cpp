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
class LinearSolverBareissTest : public ::testing::Test {};

using LinearSolverBareissTestTypes = ::testing::Types<long, int>;
TYPED_TEST_SUITE(LinearSolverBareissTest, LinearSolverBareissTestTypes);


TYPED_TEST(LinearSolverBareissTest, SimpleCase) {
    Vector<TypeParam> data = {2, 1, 1, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {7, 10};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(5), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam {11};
    expected_x[1] = TypeParam {13};
    for (size_t i = 0; i < b.Height(); ++i) {
        auto x = b[i,0];
        EXPECT_EQ(x, expected_x[i]) << "Element at index " << i << " differs.";
    }

    ASSERT_EQ(b.Height(), expected_x.len());
}

TYPED_TEST(LinearSolverBareissTest, Example4x4_1) {
    Vector<TypeParam> data = {15, 3, 7, 9, 4, 20, 0, 1, 9, 2, 5, 1, 3, 6, 8, 2};
    Vector<TypeParam> b_vec = {7, 5, 3, 11};
    Matrix<TypeParam> b(b_vec, 4, 1);
    Matrix<TypeParam> b_copy = b;
    Matrix<TypeParam> A(data, 4, 4);

    EXPECT_EQ(static_cast<TypeParam>(9139), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(4,0);
    expected_x[0] = TypeParam{-4103};
    expected_x[1] = TypeParam{2876};
    expected_x[2] = TypeParam{10801};
    expected_x[3] = TypeParam{4587};

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i,0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, Example3x3_1) {
    Vector<TypeParam> data = {1, 3, 5, 7, 9, 2, 10, 5, 8};
    Vector<TypeParam> b_vec = {17, 11, 2};
    Matrix<TypeParam> b(b_vec, 3, 1);
    Matrix<TypeParam> A(data, 3, 3);

    EXPECT_EQ(static_cast<TypeParam>(-321), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(3, 0);
    expected_x[0] = TypeParam{987};
    expected_x[1] = TypeParam{-1008};
    expected_x[2] = TypeParam{-684};

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i, 0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, ExampleMatrix_a) {
    if constexpr (std::is_same_v<TypeParam, int>) {
        GTEST_SKIP() << "Test skipped since int overflows.";
    }
    Matrix<TypeParam> A = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::a).value();
    Vector<TypeParam> b_vec = {6, 2, 3, 1, 7, 8, 9, 3, 5, 6, 3, 4, 4, 5};
    Matrix<TypeParam> b(b_vec, A.Height(), 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(-25339472), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(A.Height(), 0);
    expected_x[0] = TypeParam{-155798154};
    expected_x[1] = TypeParam{130458682};
    expected_x[2] = TypeParam{48116022};
    expected_x[3] = TypeParam{-149473910};
    expected_x[4] = TypeParam{13219710};
    expected_x[5] = TypeParam{50762572};
    expected_x[6] = TypeParam{459955446};
    expected_x[7] = TypeParam{-409276502};
    expected_x[8] = TypeParam{-228055248};
    expected_x[9] = TypeParam{83878360};
    expected_x[10] = TypeParam{-134557304};
    expected_x[11] = TypeParam{85554008};
    expected_x[12] = TypeParam{69672924};
    expected_x[13] = TypeParam{47488844};

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i, 0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, ExampleMatrix_b) {
    if constexpr (std::is_same_v<TypeParam, int>) {
        GTEST_SKIP() << "Test skipped since int overflows.";
    }
    Matrix<TypeParam> A = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::b).value();
    Vector<TypeParam> b_vec = {7, 10, 5, 8, 8, 7, 6, 2, 8, 6, 8, 4, 10, 9, 5, 7, 6, 3};
    Matrix<TypeParam> b(b_vec, A.Height(), 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(-62215), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(A.Height(), 0);
    expected_x[0] = TypeParam{77300};
    expected_x[1] = TypeParam{244620};
    expected_x[2] = TypeParam{-73060};
    expected_x[3] = TypeParam{-983790};
    expected_x[4] = TypeParam{-873375};
    expected_x[5] = TypeParam{786300};
    expected_x[6] = TypeParam{650445};
    expected_x[7] = TypeParam{-450590};
    expected_x[8] = TypeParam{791155};
    expected_x[9] = TypeParam{-814105};
    expected_x[10] = TypeParam{-542975};
    expected_x[11] = TypeParam{53120};
    expected_x[12] = TypeParam{-212575};
    expected_x[13] = TypeParam{326160};
    expected_x[14] = TypeParam{41630};
    expected_x[15] = TypeParam{201730};
    expected_x[16] = TypeParam{-109345};
    expected_x[17] = TypeParam{201730};

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i, 0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, ExampleMatrix_d) {
    Matrix<TypeParam> A = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::d).value();
    Vector<TypeParam> b_vec = {5, 7, 2, 10};
    Matrix<TypeParam> b(b_vec, A.Height(), 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(-11139), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(A.Height(), 0);
    expected_x[0] = TypeParam{-21174};
    expected_x[1] = TypeParam{10720};
    expected_x[2] = TypeParam{44685};
    expected_x[3] = TypeParam{-31283};

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i, 0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, ExampleMatrix_e) {
    Matrix<TypeParam> A = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::e).value();
    Vector<TypeParam> b_vec = {8};
    Matrix<TypeParam> b(b_vec, A.Height(), 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(14), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(A.Height(), 0);
    expected_x[0] = TypeParam{8};

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i, 0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, ExampleMatrix_f) {
    Matrix<TypeParam> A = Import<TypeParam>().ImportMatrixFromString(ExampleSquareMatrices::f).value();
    Vector<TypeParam> b_vec = {2, 4, 7, 7};
    Matrix<TypeParam> b(b_vec, A.Height(), 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(-62796), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(A.Height(), 0);
    expected_x[0] = TypeParam{-19572};
    expected_x[1] = TypeParam{62644};
    expected_x[2] = TypeParam{-29522};
    expected_x[3] = TypeParam{-22598};

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i, 0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, SingularMatrix) {
    Vector<TypeParam> data = {1, 1, 1, 1};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {1, 2};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(A.linear_solver_bareiss(b), static_cast<TypeParam>(0));
}

TYPED_TEST(LinearSolverBareissTest, IncompatibleRHSWidth) {
    Vector<TypeParam> data = {1, 2, 3, 4};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {1, 2, 3, 4};
    Matrix<TypeParam> b(b_vec, 2, 2); // Width should be 1

    EXPECT_THROW(A.linear_solver_bareiss(b), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(LinearSolverBareissTest, IncompatibleRHSHeight) {
    Vector<TypeParam> data = {1, 2, 3, 4};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {1, 2, 3};
    Matrix<TypeParam> b(b_vec, 3, 1); // Height should match A's height

    EXPECT_THROW(A.linear_solver_bareiss(b), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(LinearSolverBareissTest, ZeroSizeMatrix) {
    Matrix<TypeParam> A;
    Vector<TypeParam> b_vec = {1};
    Matrix<TypeParam> b(b_vec, 1, 1);

    EXPECT_THROW(A.linear_solver_bareiss(b), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(LinearSolverBareissTest, IdentityMatrix) {
    Vector<TypeParam> data = {1, 0, 0, 1};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {5, 8};
    Vector<TypeParam> b_copy = b_vec;
    Matrix<TypeParam> b(b_vec, 2, 1);

    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_bareiss(b));
    ASSERT_EQ(b.Height(), b_copy.len());
    auto b1 = b[0,0];
    auto b2 = b[1,0];
    EXPECT_EQ(b1, 5);
    EXPECT_EQ(b2, 8);
}

TYPED_TEST(LinearSolverBareissTest, DiagonalMatrix) {
    Vector<TypeParam> data = {2, 0, 0, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {6, 12};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(6), A.linear_solver_bareiss(b));

    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(18);
    expected_x[1] = TypeParam(24);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i,0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, UpperTriangularMatrix) {
    Vector<TypeParam> data = {2, 1, 0, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {7, 9};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(6), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(12);
    expected_x[1] = TypeParam(18);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i,0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, LowerTriangularMatrix) {
    Vector<TypeParam> data = {2, 0, 1, 3};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {6, 11};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;

    EXPECT_EQ(static_cast<TypeParam>(6), A.linear_solver_bareiss(b));

    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(18);
    expected_x[1] = TypeParam(16);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i,0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}

TYPED_TEST(LinearSolverBareissTest, MatrixWithZeroesOnDiagonalButNonSingular) {
    Vector<TypeParam> data = {0, 1, 1, 0};
    Matrix<TypeParam> A(data, 2, 2);
    Vector<TypeParam> b_vec = {5, 8};
    Matrix<TypeParam> b(b_vec, 2, 1);
    Matrix<TypeParam> b_copy = b;
    EXPECT_EQ(static_cast<TypeParam>(1), A.linear_solver_bareiss(b));
    Vector<TypeParam> expected_x(2,0);
    expected_x[0] = TypeParam(8);
    expected_x[1] = TypeParam(5);

    ASSERT_EQ(b.Height(), expected_x.len());
    for (size_t i = 0; i < b.Height(); ++i) {
        auto xi = b[i,0];
        EXPECT_EQ(xi, expected_x[i]);
    }
}