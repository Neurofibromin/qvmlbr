#include <gtest/gtest.h>
#include "../Matrix.h"
#include "../Vector.h"
#include "../Exceptions.h"
#include "../Fraction.h"

#include <stdexcept>
#include <sstream>

template <typename T>
class MatrixTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

using MatrixTypes = ::testing::Types<int, double, char, long, float, Fraction<int>, Fraction<long>>;
TYPED_TEST_SUITE(MatrixTests, MatrixTypes);

TYPED_TEST(MatrixTests, DefaultConstructor) {
    Matrix<TypeParam> matrix;
    EXPECT_EQ(0, matrix.Width());
    EXPECT_EQ(0, matrix.Height());
}

TYPED_TEST(MatrixTests, VectorSizeConstructor) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Vector<std::size_t> size{2, 3};
    Matrix<TypeParam> matrix(data, size);
    EXPECT_EQ(3, matrix.Width());
    EXPECT_EQ(2, matrix.Height());
    EXPECT_EQ(6, matrix.ElementCount());
    TypeParam T1  = matrix[0,0];
    EXPECT_EQ(1, T1);
    TypeParam T2  = matrix[1,2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, VectorWidthHeightConstructor) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> matrix(data, 2, 3);
    EXPECT_EQ(3, matrix.Width());
    EXPECT_EQ(2, matrix.Height());
    EXPECT_EQ(6, matrix.ElementCount());
    TypeParam T1 = matrix[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = matrix[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, ConstVectorSizeConstructor) {
    const Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    const Vector<std::size_t> size{2, 3};
    Matrix<TypeParam> matrix(data, size);
    EXPECT_EQ(3, matrix.Width());
    EXPECT_EQ(2, matrix.Height());
    EXPECT_EQ(6, matrix.ElementCount());
    TypeParam T1 = matrix[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = matrix[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, ConstVectorWidthHeightConstructor) {
    const Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> matrix(data, 2, 3);
    EXPECT_EQ(3, matrix.Width());
    EXPECT_EQ(2, matrix.Height());
    EXPECT_EQ(6, matrix.ElementCount());
    TypeParam T1 = matrix[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = matrix[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, MoveVectorWidthHeightConstructor) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> matrix(std::move(data), 2, 3);
    EXPECT_EQ(3, matrix.Width());
    EXPECT_EQ(2, matrix.Height());
    EXPECT_EQ(6, matrix.ElementCount());
    TypeParam T1 = matrix[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = matrix[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, CopyConstructor) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> original(data, 2, 3);
    Matrix<TypeParam> copy(original);
    EXPECT_EQ(3, copy.Width());
    EXPECT_EQ(2, copy.Height());
    EXPECT_EQ(6, copy.ElementCount());
    TypeParam T1 = copy[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = copy[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, MoveConstructor) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> original(data, 2, 3);
    Matrix<TypeParam> moved(std::move(original));
    EXPECT_EQ(3, moved.Width());
    EXPECT_EQ(2, moved.Height());
    EXPECT_EQ(6, moved.ElementCount());
    TypeParam T1 = moved[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = moved[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, CopyAssignment) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> original(data, 2, 3);
    Matrix<TypeParam> copy;
    copy = original;
    EXPECT_EQ(3, copy.Width());
    EXPECT_EQ(2, copy.Height());
    EXPECT_EQ(6, copy.ElementCount());
    TypeParam T1 = copy[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = copy[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, MoveAssignment) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> original(data, 2, 3);
    Matrix<TypeParam> moved;
    moved = std::move(original);
    EXPECT_EQ(3, moved.Width());
    EXPECT_EQ(2, moved.Height());
    EXPECT_EQ(6, moved.ElementCount());
    TypeParam T1 = moved[0, 0];
    EXPECT_EQ(1, T1);
    TypeParam T2 = moved[1, 2];
    EXPECT_EQ(6, T2);
}

TYPED_TEST(MatrixTests, IndexOperator) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> matrix(data, 2, 3);
    TypeParam T1 = matrix[0, 1];
    EXPECT_EQ(2, T1);
    matrix[1, 0] = 7;
    TypeParam T2 = matrix[1, 0];
    EXPECT_EQ(7, T2);
}

TYPED_TEST(MatrixTests, AtFunction) {
    Vector<TypeParam> data{1, 2, 3, 4, 5, 6};
    Matrix<TypeParam> matrix(data, 2, 3);
    TypeParam T1 = matrix.at(1, 0);
    EXPECT_EQ(4, T1);
    EXPECT_THROW(matrix.at(3, 0), MatrixException::rowIndexError);
    EXPECT_THROW(matrix.at(0, 3), MatrixException::colIndexError);
}

TYPED_TEST(MatrixTests, AdditionOperator) {
    Vector<TypeParam> data1{1, 2, 3, 4};
    Vector<TypeParam> data2{5, 6, 7, 8};
    Matrix<TypeParam> matrix1(data1, 2, 2);
    Matrix<TypeParam> matrix2(data2, 2, 2);
    Matrix<TypeParam> result = matrix1 + matrix2;
    TypeParam T1 = result[0, 0];
    EXPECT_EQ(6, T1);
    TypeParam T2 = result[1, 1];
    EXPECT_EQ(12, T2);
}

TYPED_TEST(MatrixTests, AdditionOperatorParallel) {
    const int testmatrixw = 1000;
    const int testmatrixlen = testmatrixw * testmatrixw;

    Vector<TypeParam> data1(testmatrixlen, 0);
    std::iota(data1.begin(), data1.end(), 0);
    Vector<TypeParam> data2(testmatrixlen, 0);
    std::iota(data2.begin(), data2.end(), 0);
    Vector<TypeParam> data3(testmatrixlen,0);
    for (int i = 0; i<testmatrixlen; i++) {
       data3[i] = data1[i] + data2[i];
    }
    Matrix<TypeParam> matrix1(data1, testmatrixw, testmatrixw);
    Matrix<TypeParam> matrix2(data2, testmatrixw, testmatrixw);
    Matrix<TypeParam> result = matrix1 + matrix2;
    // std::cout << result << std::endl;
    // std::cout << matrix1 << std::endl;
    // std::cout << matrix2 << std::endl;
    // std::cout << data3 << std::endl;
    int k = 0;
    for (int i = 0; i < testmatrixw; i++) {
        for (int j = 0; j < testmatrixw; j++) {
            TypeParam T1 = result[i, j];
            TypeParam T2 = data3[k];
            k++;
            EXPECT_EQ(T2, T1);
        }
    }
}

TYPED_TEST(MatrixTests, AdditionOperatorIncompatibleSizes) {
    Vector<TypeParam> data1{1, 2, 3, 4};
    Vector<TypeParam> data2{5, 6, 7};
    Matrix<TypeParam> matrix1(data1, 2, 2);
    Matrix<TypeParam> matrix2(data2, 1, 3);
    EXPECT_THROW(matrix1 + matrix2, MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(MatrixTests, DimensionsFunction) {
    Vector<TypeParam> data{1, 2, 3, 4};
    Matrix<TypeParam> matrix(data, 2, 2);
    Pair<std::size_t, size_t> dims = matrix.dimensions();
    std::size_t D1 = dims.first();
    EXPECT_EQ(2, D1);
    std::size_t D2 = dims.second();
    EXPECT_EQ(2, D2);
}

TYPED_TEST(MatrixTests, MatrixMultiplicationValid) {
    using T = TypeParam;
    Vector<T> v1 = {1, 2, 3, 4, 5, 6};
    Vector<T> v2 = {7, 8, 9, 10, 11, 12};
    Matrix<T> m1(v1, 2, 3);
    Matrix<T> m2(v2, 3, 2);

    Matrix<T> result = m1 * m2;

    std::size_t height = result.Height();
    std::size_t width = result.Width();
    T element00 = result[0, 0];
    T element01 = result[0, 1];
    T element10 = result[1, 0];
    T element11 = result[1, 1];

    T reselement00 = m1[0, 0] * m2[0, 0] + m1[0, 1] * m2[1, 0] + m1[0, 2] * m2[2, 0];
    T reselement01 = m1[0, 0] * m2[0, 1] + m1[0, 1] * m2[1, 1] + m1[0, 2] * m2[2, 1];
    T reselement10 = m1[1, 0] * m2[0, 0] + m1[1, 1] * m2[1, 0] + m1[1, 2] * m2[2, 0];
    T reselement11 = m1[1, 0] * m2[0, 1] + m1[1, 1] * m2[1, 1] + m1[1, 2] * m2[2, 1];

    ASSERT_EQ(height, 2);
    ASSERT_EQ(width, 2);
    ASSERT_EQ(element00, reselement00);
    ASSERT_EQ(element01, reselement01);
    ASSERT_EQ(element10, reselement10);
    ASSERT_EQ(element11, reselement11);
}


TYPED_TEST(MatrixTests, MatrixMultiplicationIncompatibleSizes) {
    using T = TypeParam;
    Vector<T> v1 = {1, 2, 3, 4};
    Vector<T> v2 = {5, 6, 7, 8, 9, 10};
    Matrix<T> m1(v1, 2, 2);
    Matrix<T> m2(v2, 3, 2);

    ASSERT_THROW(m1 * m2, MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(MatrixTests, MatrixMultiplicationSingleElement) {
    using T = TypeParam;
    Vector<T> v1 = {5};
    Vector<T> v2 = {2};
    Matrix<T> m1(v1, 1, 1);
    Matrix<T> m2(v2, 1, 1);

    Matrix<T> result = m1 * m2;

    std::size_t height = result.Height();
    std::size_t width = result.Width();
    T element00 = result[0, 0];

    ASSERT_EQ(height, 1);
    ASSERT_EQ(width, 1);
    ASSERT_EQ(element00, 5 * 2);
}

TYPED_TEST(MatrixTests, MatrixMultiplicationZeroMatrix) {
    using T = TypeParam;
    Matrix<T> m1(2, 2);
    Matrix<T> m2(2, 2);

    Matrix<T> result = m1 * m2;

    std::size_t height = result.Height();
    std::size_t width = result.Width();
    T element00 = result[0, 0];
    T element01 = result[0, 1];
    T element10 = result[1, 0];
    T element11 = result[1, 1];

    ASSERT_EQ(height, 2);
    ASSERT_EQ(width, 2);
    ASSERT_EQ(element00, 0);
    ASSERT_EQ(element01, 0);
    ASSERT_EQ(element10, 0);
    ASSERT_EQ(element11, 0);
}

TYPED_TEST(MatrixTests, MatrixMultiplicationOneByOne) {
    using T = TypeParam;
    Vector<T> v1 = {2};
    Vector<T> v2 = {3};
    Matrix<T> m1(v1, 1, 1);
    Matrix<T> m2(v2, 1, 1);
    Matrix<T> result = m1 * m2;
    std::size_t height = result.Height();
    std::size_t width = result.Width();
    T element00 = result[0, 0];
    ASSERT_EQ(height, 1);
    ASSERT_EQ(width, 1);
    ASSERT_EQ(element00, 6);
}

TYPED_TEST(MatrixTests, MatrixMultiplicationOneByN) {
    using T = TypeParam;
    Vector<T> v1 = {1, 2, 3};
    Vector<T> v2 = {4, 5, 6};
    Matrix<T> m1(v1, 1, 3);
    Matrix<T> m2(v2, 3, 1);

    Matrix<T> result = m1 * m2;

    std::size_t height = result.Height();
    std::size_t width = result.Width();
    T element00 = result[0, 0];

    ASSERT_EQ(height, 1);
    ASSERT_EQ(width, 1);
    ASSERT_EQ(element00, 1 * 4 + 2 * 5 + 3 * 6);
}

TYPED_TEST(MatrixTests, MatrixMultiplicationNByOne) {
    using T = TypeParam;
    Vector<T> v1 = {1, 2, 3};
    Vector<T> v2 = {4, 5, 6};
    Matrix<T> m1(v1, 3, 1);
    Matrix<T> m2(v2, 1, 3);

    Matrix<T> result = m1 * m2;

    std::size_t height = result.Height();
    std::size_t width = result.Width();
    T element00 = result[0, 0];
    T element01 = result[0, 1];
    T element02 = result[0, 2];
    T element10 = result[1, 0];
    T element11 = result[1, 1];
    T element12 = result[1, 2];
    T element20 = result[2, 0];
    T element21 = result[2, 1];
    T element22 = result[2, 2];

    ASSERT_EQ(height, 3);
    ASSERT_EQ(width, 3);
    ASSERT_EQ(element00, 4);
    ASSERT_EQ(element01, 5);
    ASSERT_EQ(element02, 6);
    ASSERT_EQ(element10, 8);
    ASSERT_EQ(element11, 10);
    ASSERT_EQ(element12, 12);
    ASSERT_EQ(element20, 12);
    ASSERT_EQ(element21, 15);
    ASSERT_EQ(element22, 18);
}

TYPED_TEST(MatrixTests, GetIdentityMatrix) {
    using T = TypeParam;
    std::size_t size = 3;
    Matrix<T> identity = Matrix<T>::GetIdentityMatrix(size);

    std::size_t height = identity.Height();
    std::size_t width = identity.Width();

    ASSERT_EQ(height, size);
    ASSERT_EQ(width, size);

    for (std::size_t i = 0; i < size; ++i) {
        for (std::size_t j = 0; j < size; ++j) {
            auto temp = identity[i, j];
            if (i == j) {
                ASSERT_EQ(temp, 1);
            } else {
                ASSERT_EQ(temp, 0);
            }
        }
    }
}

TYPED_TEST(MatrixTests, SwapRows) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix(data, 2, 3);
    // 1 2 3
    // 4 5 6

    matrix.swap_rows(0, 1);

    T element00 = matrix[0, 0];
    T element01 = matrix[0, 1];
    T element02 = matrix[0, 2];
    T element10 = matrix[1, 0];
    T element11 = matrix[1, 1];
    T element12 = matrix[1, 2];

    ASSERT_EQ(element00, 4);
    ASSERT_EQ(element01, 5);
    ASSERT_EQ(element02, 6);
    ASSERT_EQ(element10, 1);
    ASSERT_EQ(element11, 2);
    ASSERT_EQ(element12, 3);
}

TYPED_TEST(MatrixTests, Transpose) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix(data, 2, 3);

    Matrix<T> transposed = matrix.Transpose();

    std::size_t height = transposed.Height();
    std::size_t width = transposed.Width();
    T element00 = transposed[0, 0];
    T element01 = transposed[0, 1];
    T element10 = transposed[1, 0];
    T element11 = transposed[1, 1];
    T element20 = transposed[2, 0];
    T element21 = transposed[2, 1];

    ASSERT_EQ(height, 3);
    ASSERT_EQ(width, 2);
    ASSERT_EQ(element00, 1);
    ASSERT_EQ(element01, 4);
    ASSERT_EQ(element10, 2);
    ASSERT_EQ(element11, 5);
    ASSERT_EQ(element20, 3);
    ASSERT_EQ(element21, 6);
}

TYPED_TEST(MatrixTests, Flip) {
    using T = TypeParam;
    Vector<T> data;
    if constexpr (IsFraction<T>::value){
        for(auto &v : {1, 2, 3, 4, 5, 6}){
            data.push_back(v);
        }
    }
    else {
        data = Vector<T>{1, 2, 3, 4, 5, 6};

    }
    Matrix<T> matrix(data, 2, 3);

    matrix.flip();

    std::size_t height = matrix.Height();
    std::size_t width = matrix.Width();
    T element00 = matrix[0, 0];
    T element01 = matrix[0, 1];
    T element10 = matrix[1, 0];
    T element11 = matrix[1, 1];
    T element20 = matrix[2, 0];
    T element21 = matrix[2, 1];

    ASSERT_EQ(height, 3);
    ASSERT_EQ(width, 2);
    ASSERT_EQ(element00, 1);
    ASSERT_EQ(element01, 4);
    ASSERT_EQ(element10, 2);
    ASSERT_EQ(element11, 5);
    ASSERT_EQ(element20, 3);
    ASSERT_EQ(element21, 6);
}

TYPED_TEST(MatrixTests, SwapColumns) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix(data, 2, 3);
    // 1 2 3
    // 4 5 6

    matrix.swap_columns(0, 2);

    T element00 = matrix[0, 0];
    T element01 = matrix[0, 1];
    T element02 = matrix[0, 2];
    T element10 = matrix[1, 0];
    T element11 = matrix[1, 1];
    T element12 = matrix[1, 2];

    ASSERT_EQ(element00, 3);
    ASSERT_EQ(element01, 2);
    ASSERT_EQ(element02, 1);
    ASSERT_EQ(element10, 6);
    ASSERT_EQ(element11, 5);
    ASSERT_EQ(element12, 4);

    ASSERT_THROW(matrix.swap_columns(0, 3), MatrixException::indexError);
}

TYPED_TEST(MatrixTests, AddRowToRow) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix(data, 2, 3);
    // 1 2 3
    // 4 5 6
    matrix.add_row_to_row(0, 1);

    T element00 = matrix[0, 0];
    T element01 = matrix[0, 1];
    T element02 = matrix[0, 2];
    T element10 = matrix[1, 0];
    T element11 = matrix[1, 1];
    T element12 = matrix[1, 2];

    ASSERT_EQ(element00, 1);
    ASSERT_EQ(element01, 2);
    ASSERT_EQ(element02, 3);
    ASSERT_EQ(element10, 5);
    ASSERT_EQ(element11, 7);
    ASSERT_EQ(element12, 9);

    matrix.add_row_to_row(0, 1, 2);

    element10 = matrix[1, 0];
    element11 = matrix[1, 1];
    element12 = matrix[1, 2];

    ASSERT_EQ(element10, 7);
    ASSERT_EQ(element11, 11);
    ASSERT_EQ(element12, 15);

    ASSERT_THROW(matrix.add_row_to_row(0, 2), MatrixException::indexError);
}

TYPED_TEST(MatrixTests, MultiplyRowByNumberLong) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix(data, 2, 3);
    // 1 2 3
    // 4 5 6

    matrix.multiply_row_by_number(0, static_cast<long>(2));

    T element00 = matrix[0, 0];
    T element01 = matrix[0, 1];
    T element02 = matrix[0, 2];
    T element10 = matrix[1, 0];
    T element11 = matrix[1, 1];
    T element12 = matrix[1, 2];

    ASSERT_EQ(element00, 2);
    ASSERT_EQ(element01, 4);
    ASSERT_EQ(element02, 6);
    ASSERT_EQ(element10, 4);
    ASSERT_EQ(element11, 5);
    ASSERT_EQ(element12, 6);

    ASSERT_THROW(matrix.multiply_row_by_number(2, static_cast<long>(2)), MatrixException::indexError);
}

TYPED_TEST(MatrixTests, MultiplyRowByNumberDouble) {
    using T = TypeParam;
    if constexpr (std::is_floating_point_v<T>) {
        Vector<T> data{1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
        Matrix<T> matrix(data, 2, 3);
        // 1 2 3
        // 4 5 6

        matrix.multiply_row_by_number(0, 1.5);

        T element00 = matrix[0, 0];
        T element01 = matrix[0, 1];
        T element02 = matrix[0, 2];
        T element10 = matrix[1, 0];
        T element11 = matrix[1, 1];
        T element12 = matrix[1, 2];

        ASSERT_EQ(element00, 1.5);
        ASSERT_EQ(element01, 3.0);
        ASSERT_EQ(element02, 4.5);
        ASSERT_EQ(element10, 4.0);
        ASSERT_EQ(element11, 5.0);
        ASSERT_EQ(element12, 6.0);

        ASSERT_THROW(matrix.multiply_row_by_number(2, 1.5), MatrixException::indexError);
    } else {
        GTEST_SKIP() << "Test skipped since TypeParam is not a floating point type.";
    }
}

TYPED_TEST(MatrixTests, MultiplyColumnByNumberLong) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix(data, 2, 3);
    // 1 2 3
    // 4 5 6

    matrix.multiply_column_by_number(1, static_cast<long>(2));

    T element00 = matrix[0, 0];
    T element01 = matrix[0, 1];
    T element02 = matrix[0, 2];
    T element10 = matrix[1, 0];
    T element11 = matrix[1, 1];
    T element12 = matrix[1, 2];

    ASSERT_EQ(element00, 1);
    ASSERT_EQ(element01, 4);
    ASSERT_EQ(element02, 3);
    ASSERT_EQ(element10, 4);
    ASSERT_EQ(element11, 10);
    ASSERT_EQ(element12, 6);

    ASSERT_THROW(matrix.multiply_column_by_number(3, static_cast<long>(2)), MatrixException::indexError);
}

TYPED_TEST(MatrixTests, MultiplyColumnByNumberDouble) {
    using T = TypeParam;
    if constexpr (std::is_floating_point_v<T>) {
        Vector<T> data{1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
        Matrix<T> matrix(data, 2, 3);

        matrix.multiply_column_by_number(1, 1.5);

        T element00 = matrix[0, 0];
        T element01 = matrix[0, 1];
        T element02 = matrix[0, 2];
        T element10 = matrix[1, 0];
        T element11 = matrix[1, 1];
        T element12 = matrix[1, 2];

        ASSERT_EQ(element00, 1.0);
        ASSERT_EQ(element01, 3.0);
        ASSERT_EQ(element02, 3.0);
        ASSERT_EQ(element10, 4.0);
        ASSERT_EQ(element11, 7.5);
        ASSERT_EQ(element12, 6.0);

        ASSERT_THROW(matrix.multiply_column_by_number(3, 1.5), MatrixException::indexError);
    } else {
        GTEST_SKIP() << "Test skipped since TypeParam is not a floating point type.";
    }
}

TYPED_TEST(MatrixTests, Pow) {
    using T = TypeParam;
    if constexpr (std::is_same_v<T, char>) {
        GTEST_SKIP() << "Test skipped since pow is not supported for char.";
    } else if constexpr (Product_available<T>) {
        Vector<T> data{1, 2, 3, 4};
        Matrix<T> matrix(data, 2, 2);

        // Test exponent 0
        Matrix<T> result0 = matrix.pow(0);
        T element00 = result0[0, 0];
        T element01 = result0[0, 1];
        T element10 = result0[1, 0];
        T element11 = result0[1, 1];
        ASSERT_EQ(result0.Width(), 2);
        ASSERT_EQ(result0.Height(), 2);
        ASSERT_EQ(element00, 1);
        ASSERT_EQ(element01, 0);
        ASSERT_EQ(element10, 0);
        ASSERT_EQ(element11, 1);

        // Test exponent 1
        Matrix<T> result1 = matrix.pow(1);
        element00 = result1[0, 0];
        element01 = result1[0, 1];
        element10 = result1[1, 0];
        element11 = result1[1, 1];
        ASSERT_EQ(result1.Width(), 2);
        ASSERT_EQ(result1.Height(), 2);
        ASSERT_EQ(element00, 1);
        ASSERT_EQ(element01, 2);
        ASSERT_EQ(element10, 3);
        ASSERT_EQ(element11, 4);

        // Test exponent 1
        Vector<T> data_2{4,7,2,6};
        Matrix<T> matrix_2(data_2, 2, 2);
        Matrix<T> result1b = matrix_2.pow(1);
        element00 = result1b[0, 0];
        element01 = result1b[0, 1];
        element10 = result1b[1, 0];
        element11 = result1b[1, 1];
        ASSERT_EQ(result1.Width(), 2);
        ASSERT_EQ(result1.Height(), 2);
        ASSERT_EQ(element00, 4);
        ASSERT_EQ(element01, 7);
        ASSERT_EQ(element10, 2);
        ASSERT_EQ(element11, 6);

        // Test exponent 2
        Matrix<T> result2 = matrix.pow(2);
        T b_element00 = result2[0, 0];
        T b_element01 = result2[0, 1];
        T b_element10 = result2[1, 0];
        T b_element11 = result2[1, 1];
        ASSERT_EQ(result2.Width(), 2);
        ASSERT_EQ(result2.Height(), 2);
        ASSERT_EQ(b_element00, 7);
        ASSERT_EQ(b_element01, 10);
        ASSERT_EQ(b_element10, 15);
        ASSERT_EQ(b_element11, 22);

        // Test exponent 3
        Matrix<T> result3 = matrix.pow(3);
        T c_element00 = result3[0, 0];
        T c_element01 = result3[0, 1];
        T c_element10 = result3[1, 0];
        T c_element11 = result3[1, 1];
        ASSERT_EQ(result3.Width(), 2);
        ASSERT_EQ(result3.Height(), 2);
        ASSERT_EQ(c_element00, 37);
        ASSERT_EQ(c_element01, 54);
        ASSERT_EQ(c_element10, 81);
        ASSERT_EQ(c_element11, 118);

        // Test exponent 4
        Matrix<T> result4 = matrix.pow(4);
        T d_element00 = result4[0, 0];
        T d_element01 = result4[0, 1];
        T d_element10 = result4[1, 0];
        T d_element11 = result4[1, 1];
        ASSERT_EQ(result4.Width(), 2);
        ASSERT_EQ(result4.Height(), 2);
        ASSERT_EQ(d_element00, 199);
        ASSERT_EQ(d_element01, 290);
        ASSERT_EQ(d_element10, 435);
        ASSERT_EQ(d_element11, 634);

        // Test exponent 5
        Matrix<T> result5 = matrix.pow(5);
        T e_element00 = result5[0, 0];
        T e_element01 = result5[0, 1];
        T e_element10 = result5[1, 0];
        T e_element11 = result5[1, 1];
        ASSERT_EQ(result5.Width(), 2);
        ASSERT_EQ(result5.Height(), 2);
        ASSERT_EQ(e_element00, 1069);
        ASSERT_EQ(e_element01, 1558);
        ASSERT_EQ(e_element10, 2337);
        ASSERT_EQ(e_element11, 3406);

        Vector<T> data_10{2,1,1,2};
        Matrix<T> ten {data_10, 2, 2};
        Matrix<T> result10 = ten.pow(10);
        T f_element00 = result10[0, 0];
        T f_element01 = result10[0, 1];
        T f_element10 = result10[1, 0];
        T f_element11 = result10[1, 1];
        ASSERT_EQ(result10.Width(), 2);
        ASSERT_EQ(result10.Height(), 2);
        ASSERT_EQ(f_element00, 29525);
        ASSERT_EQ(f_element01, 29524);
        ASSERT_EQ(f_element10, 29524);
        ASSERT_EQ(f_element11, 29525);

        Matrix<T> powed{};
        Vector<T> data_3{17,3,5,2,0,1,2,4,8,11,7,2,13,5,1,1};
        ASSERT_EQ(data_3.len(), 16);
        Matrix<T> matrix_3(data_3, 4, 4);
        Matrix<T> multiplied = Matrix<T>::GetIdentityMatrix(4);
        for (std::size_t i = 0; i < 5; ++i) {
            powed = matrix_3.pow(i);
            for (std::size_t j = 0; j < 4; ++j) {
                for (int k = 0; k < 4; ++k) {
                    T one = multiplied[j, k];
                    T two = powed[j, k];
                    ASSERT_EQ(one, two);
                }
            }
            multiplied = multiplied * matrix_3;
        }

        Vector<T> data2{1, 2, 3, 4, 5, 6};
        Matrix<T> matrix2(data2, 2, 3);
        ASSERT_THROW(matrix2.pow(2), MatrixException::NotSquareMatrix);
    } else {
        GTEST_SKIP() << "Test skipped since TypeParam does not support product.";
    }
}

TYPED_TEST(MatrixTests, Trace) {
    using T = TypeParam;
    if constexpr (Sum_available<T>) {
        Vector<T> data{1, 2, 3, 4, 5, 6, 7, 8, 9};
        Matrix<T> matrix(data, 3, 3);

        T trace = matrix.trace();

        ASSERT_EQ(trace, 15);

        Vector<T> data2{1, 2, 3, 4, 5, 6};
        Matrix<T> matrix2(data2, 2, 3);
        ASSERT_THROW(matrix2.trace(), MatrixException::NotSquareMatrix);
    } else {
        GTEST_SKIP() << "Test skipped since TypeParam does not support sum.";
    }
}

TYPED_TEST(MatrixTests, AugmentWithMatrix) {
    using T = TypeParam;
    Vector<T> data1{1, 2, 3, 4};
    Vector<T> data2{5, 6, 7, 8};
    Matrix<T> matrix1(data1, 2, 2);
    Matrix<T> matrix2(data2, 2, 2);

    Matrix<T> augmented = matrix1.Augment_with_matrix(matrix2);

    ASSERT_EQ(augmented.Width(), 4);
    ASSERT_EQ(augmented.Height(), 2);
    T f_element00 = augmented[0, 0];
    T f_element01 = augmented[0, 1];
    T f_element02 = augmented[0, 2];
    T f_element03 = augmented[0, 3];
    T f_element10 = augmented[1, 0];
    T f_element11 = augmented[1, 1];
    T f_element12 = augmented[1, 2];
    T f_element13 = augmented[1, 3];
    ASSERT_EQ(f_element00, 1);
    ASSERT_EQ(f_element01, 2);
    ASSERT_EQ(f_element02, 5);
    ASSERT_EQ(f_element03, 6);
    ASSERT_EQ(f_element10, 3);
    ASSERT_EQ(f_element11, 4);
    ASSERT_EQ(f_element12, 7);
    ASSERT_EQ(f_element13, 8);

    Vector<T> data3{1, 2, 3};
    Matrix<T> matrix3(data3, 1, 3);
    ASSERT_THROW(matrix1.Augment_with_matrix(matrix3), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(MatrixTests, AugmentWithIdentity) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4};
    Matrix<T> matrix(data, 2, 2);

    Matrix<T> augmented = matrix.Augment_with_identity();
    T f_element00 = augmented[0, 0];
    T f_element01 = augmented[0, 1];
    T f_element02 = augmented[0, 2];
    T f_element03 = augmented[0, 3];
    T f_element10 = augmented[1, 0];
    T f_element11 = augmented[1, 1];
    T f_element12 = augmented[1, 2];
    T f_element13 = augmented[1, 3];
    ASSERT_EQ(augmented.Width(), 4);
    ASSERT_EQ(augmented.Height(), 2);
    ASSERT_EQ(f_element00, 1);
    ASSERT_EQ(f_element01, 2);
    ASSERT_EQ(f_element02, 1);
    ASSERT_EQ(f_element03, 0);
    ASSERT_EQ(f_element10, 3);
    ASSERT_EQ(f_element11, 4);
    ASSERT_EQ(f_element12, 0);
    ASSERT_EQ(f_element13, 1);
}

TYPED_TEST(MatrixTests, AugmentWithMatrixSameHeight) {
    const std::size_t height = 1000;
    const std::size_t width1 = 1000;
    const std::size_t width2 = 500;
    const std::size_t totalWidth = width1 + width2;
    Vector<TypeParam> data1(height * width1,0);
    std::iota(data1.begin(), data1.end(), 1);
    Vector<TypeParam> data2(height * width2,0);
    std::iota(data2.begin(), data2.end(), 1001);

    Matrix<TypeParam> matrix1(data1, height, width1);
    Matrix<TypeParam> matrix2(data2, height, width2);
    Matrix<TypeParam> result = matrix1.Augment_with_matrix(matrix2);

    ASSERT_EQ(result.Height(), height);
    ASSERT_EQ(result.Width(), totalWidth);

    for (std::size_t i = 0; i < height; ++i) {
        for (std::size_t j = 0; j < width1; ++j) {
            TypeParam t1 = result[i, j];
            EXPECT_EQ(t1, static_cast<TypeParam>(1 + i * width1 + j));
        }
        for (std::size_t j = 0; j < width2; ++j) {
            TypeParam t2 = result[i, width1+ j];
            EXPECT_EQ(t2, static_cast<TypeParam>(1001 + i * width2 + j));
        }
    }
}

TYPED_TEST(MatrixTests, AugmentWithMatrixDifferentHeightsThrowsException) {
    const std::size_t height1 = 1000;
    const std::size_t height2 = 500;
    const std::size_t width1 = 100;
    const std::size_t width2 = 100;
    Vector<TypeParam> data1(height1 * width1, 0);
    Vector<TypeParam> data2(height2 * width2, 0);
    Matrix<TypeParam> matrix1(data1, height1, width1);
    Matrix<TypeParam> matrix2(data2, height2, width2);

    EXPECT_THROW(matrix1.Augment_with_matrix(matrix2), MatrixException::IncompatibleMatrixSize);
}

TYPED_TEST(MatrixTests, AugmentWithMatrixLargeMatrices) {
    const std::size_t height = 1000;
    const std::size_t width1 = 1000;
    const std::size_t width2 = 1000;
    const std::size_t totalWidth = width1 + width2;
    Vector<TypeParam> data1(height * width1,0);
    std::iota(data1.begin(), data1.end(), 1);
    Vector<TypeParam> data2(height * width2,0);
    std::iota(data2.begin(), data2.end(), 1000001);

    Matrix<TypeParam> matrix1(data1, height, width1);
    Matrix<TypeParam> matrix2(data2, height, width2);
    Matrix<TypeParam> result = matrix1.Augment_with_matrix(matrix2);

    ASSERT_EQ(result.Height(), height);
    ASSERT_EQ(result.Width(), totalWidth);

    for (std::size_t i = 0; i < height; ++i) {
        for (std::size_t j = 0; j < width1; ++j) {
            TypeParam t1 = result[i, j];
            EXPECT_EQ(t1, static_cast<TypeParam>(1 + i * width1 + j));
        }
        for (std::size_t j = 0; j < width2; ++j) {
            TypeParam t2 = result[i, width1+ j];
            EXPECT_EQ(t2, static_cast<TypeParam>(1000001 + i * width2 + j));
        }
    }
}

TYPED_TEST(MatrixTests, SplitAugmented) {
    using T = TypeParam;
    Vector<T> data{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix(data, 2, 3);
    // 1 2 3
    // 4 5 6
    Matrix<T> augmented = matrix.Augment_with_identity();
    // 1 2 3 1 0
    // 4 5 6 0 1

    Pair<Matrix<T>,Matrix<T>> split = augmented.Split_augmented();

    Matrix<T> left = split.first();
    Matrix<T> right = split.second();
    T left00 = left[0, 0];
    T left01 = left[0, 1];
    T left02 = left[0, 2];
    T left10 = left[1, 0];
    T left11 = left[1, 1];
    T left12 = left[1, 2];
    T right00 = right[0, 0];
    T right01 = right[0, 1];
    T right10 = right[1, 0];
    T right11 = right[1, 1];

    ASSERT_EQ(left.Height(), 2);
    ASSERT_EQ(left.Width(), 3);
    ASSERT_EQ(left00, 1);
    ASSERT_EQ(left01, 2);
    ASSERT_EQ(left02, 3);
    ASSERT_EQ(left10, 4);
    ASSERT_EQ(left11, 5);
    ASSERT_EQ(left12, 6);

    ASSERT_EQ(right.Width(), 2);
    ASSERT_EQ(right.Height(), 2);
    ASSERT_EQ(right00, 1);
    ASSERT_EQ(right01, 0);
    ASSERT_EQ(right10, 0);
    ASSERT_EQ(right11, 1);



    Vector<T> data2{1, 2, 3, 4, 5, 6};
    Matrix<T> matrix2(data2, 3, 2);
    // 1 2
    // 3 4
    // 5 6
    Matrix<T> augmented2 = matrix2.Augment_with_identity();
    // 1 2 1 0 0
    // 3 4 0 1 0
    // 5 6 0 0 1



    Pair<Matrix<T>,Matrix<T>> split2 = augmented2.Split_augmented();

    Matrix<T> left2 = split2.first();
    Matrix<T> right2 = split2.second();
    T left_2_00 = left2[0, 0];
    T left_2_01 = left2[0, 1];
    T left_2_10 = left2[1, 0];
    T left_2_11 = left2[1, 1];
    T left_2_20 = left2[2, 0];
    T left_2_21 = left2[2, 1];
    T right_2_00 = right2[0, 0];
    T right_2_01 = right2[0, 1];
    T right_2_02 = right2[0, 2];
    T right_2_10 = right2[1, 0];
    T right_2_11 = right2[1, 1];
    T right_2_12 = right2[1, 2];
    T right_2_20 = right2[2, 0];
    T right_2_21 = right2[2, 1];
    T right_2_22 = right2[2, 2];

    ASSERT_EQ(left2.Height(), 3);
    ASSERT_EQ(left2.Width(), 2);
    ASSERT_EQ(left_2_00, 1);
    ASSERT_EQ(left_2_01, 2);
    ASSERT_EQ(left_2_10, 3);
    ASSERT_EQ(left_2_11, 4);
    ASSERT_EQ(left_2_20, 5);
    ASSERT_EQ(left_2_21, 6);

    ASSERT_EQ(right2.Width(), 3);
    ASSERT_EQ(right2.Height(), 3);
    ASSERT_EQ(right_2_00, 1);
    ASSERT_EQ(right_2_01, 0);
    ASSERT_EQ(right_2_02, 0);
    ASSERT_EQ(right_2_10, 0);
    ASSERT_EQ(right_2_11, 1);
    ASSERT_EQ(right_2_12, 0);
    ASSERT_EQ(right_2_20, 0);
    ASSERT_EQ(right_2_21, 0);
    ASSERT_EQ(right_2_22, 1);

    Vector<T> data3{1, 2, 3, 4};
    Matrix<T> matrix3(data3, 2, 2);
    ASSERT_THROW(matrix3.Split_augmented(), MatrixException::IncompatibleMatrixSize);
}