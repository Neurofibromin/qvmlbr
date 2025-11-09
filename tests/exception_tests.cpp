#include <gtest/gtest.h>
#include "../Exceptions.h"
#include <stdexcept>
#include <sstream>

TEST(MatrixExceptionTests, MatrixError_ConstructorAndWhat) {
    MatrixException::MatrixError error("Test reason");
    EXPECT_STREQ("Test reason", error.what());
    EXPECT_EQ("Test reason", error.reason);
}

TEST(MatrixExceptionTests, indexError_ConstructorAndWhat) {
    MatrixException::indexError error(5, "Custom reason");
    EXPECT_STREQ("Custom reason, index = 5", error.what());
    EXPECT_EQ("Custom reason, index = 5", error.reason);
    EXPECT_EQ(5, error.index);
}

TEST(MatrixExceptionTests, rowIndexError_ConstructorAndWhat) {
    MatrixException::rowIndexError error(10);
    EXPECT_STREQ("Bad row index, index = 10", error.what());
    EXPECT_EQ(10, error.index);
}

TEST(MatrixExceptionTests, colIndexError_ConstructorAndWhat) {
    MatrixException::colIndexError error(20);
    EXPECT_STREQ("Bad col index, index = 20", error.what());
    EXPECT_EQ(20, error.index);
}

TEST(MatrixExceptionTests, IncompatibleMatrixSize_ConstructorAndWhat) {
    MatrixException::IncompatibleMatrixSize error("Test incompatible size");
    EXPECT_STREQ("Test incompatible sizeMatrix sizes were incompatible", error.what());
    EXPECT_EQ("Test incompatible sizeMatrix sizes were incompatible", error.reason);
}

TEST(MatrixExceptionTests, NotSquareMatrix_ConstructorAndWhat) {
    MatrixException::NotSquareMatrix error("Test not square");
    EXPECT_STREQ("Test not squareMatrix sizes were incompatibleMatrix is not square!", error.what());
    EXPECT_EQ("Test not squareMatrix sizes were incompatibleMatrix is not square!", error.reason);
}

TEST(MatrixExceptionTests, MatrixDeterminantNotNull_ConstructorAndWhat) {
    MatrixException::MatrixDeterminantNotNull error("Det not null");
    EXPECT_STREQ("Det not nullThe determinant of the matrix is not null!", error.what());
    EXPECT_EQ("Det not nullThe determinant of the matrix is not null!", error.reason);
}

TEST(MatrixExceptionTests, MatrixDeterminantNull_ConstructorAndWhat) {
    MatrixException::MatrixDeterminantNull error("Det is null");
    EXPECT_STREQ("Det is nullThe determinant of the matrix is null!", error.what());
    EXPECT_EQ("Det is nullThe determinant of the matrix is null!", error.reason);
}


TEST(GraphExceptionTests, GraphError_ConstructorAndWhat) {
    GraphException::GraphError error("Graph test reason");
    EXPECT_STREQ("Graph test reason", error.what());
    EXPECT_EQ("Graph test reason", error.reason);
}

TEST(GraphExceptionTests, IncompatibleGraphRepresentation_ConstructorAndWhat) {
    GraphException::IncompatibleGraphRepresentation error("Graph incompatible rep");
    EXPECT_STREQ("Graph incompatible rep Graph representation not compatible with feature!", error.what());
    EXPECT_EQ("Graph incompatible rep Graph representation not compatible with feature!", error.reason);
}


TEST(VectorExceptionsTests, VectorError_ConstructorAndWhat) {
    VectorExceptions::VectorError error("Vector test reason");
    EXPECT_STREQ("Vector test reason", error.what());
    EXPECT_EQ("Vector test reason", error.reason);
}

TEST(VectorExceptionsTests, VectorIndexOutOfRange_ConstructorAndWhat) {
    VectorExceptions::VectorIndexOutOfRange error(5, 3);
    EXPECT_STREQ("Vector index out of rangeIndex: 5, Vector size: 3", error.what());
    EXPECT_EQ("Vector index out of rangeIndex: 5, Vector size: 3", error.reason);
}

TEST(VectorExceptionsTests, VectorEmpty_ConstructorAndWhat) {
    VectorExceptions::VectorEmpty error("Custom empty reason");
    EXPECT_STREQ("Custom empty reason", error.what());
    EXPECT_EQ("Custom empty reason", error.reason);
}

TEST(VectorExceptionsTests, IncompatibleVectorSizes_ConstructorAndWhat) {
    VectorExceptions::IncompatibleVectorSizes error("Sizes mismatch");
    EXPECT_STREQ("Sizes mismatch", error.what());
    EXPECT_EQ("Sizes mismatch", error.reason);
}


TEST(TensorExceptionTests, TensorError_ConstructorAndWhat) {
    TensorException::TensorError error("Tensor test reason");
    EXPECT_STREQ("Tensor test reason", error.what());
    EXPECT_EQ("Tensor test reason", error.reason);
}

TEST(TensorExceptionTests, TensorIndexError_ConstructorAndWhat) {
    TensorException::indexError error(5, "Tensor custom reason");
    EXPECT_STREQ("Tensor custom reason, index = 5", error.what());
    EXPECT_EQ("Tensor custom reason, index = 5", error.reason);
    EXPECT_EQ(5, error.index);
}

TEST(TensorExceptionTests, TensorRowIndexError_ConstructorAndWhat) {
    TensorException::rowIndexError error(10);
    EXPECT_STREQ("Bad row index, index = 10", error.what());
    EXPECT_EQ(10, error.index);
}

TEST(TensorExceptionTests, TensorColIndexError_ConstructorAndWhat) {
    TensorException::colIndexError error(20);
    EXPECT_STREQ("Bad col index, index = 20", error.what());
    EXPECT_EQ(20, error.index);
}

TEST(TensorExceptionTests, IncompatibleTensorSize_ConstructorAndWhat) {
    TensorException::IncompatibleTensorSize error("Tensor incompatible size");
    EXPECT_STREQ("Tensor incompatible sizeTensor sizes were incompatible", error.what());
    EXPECT_EQ("Tensor incompatible sizeTensor sizes were incompatible", error.reason);
}

TEST(TensorExceptionTests, NotSquareTensor_ConstructorAndWhat) {
    TensorException::NotSquareTensor error("Tensor not square");
    EXPECT_STREQ("Tensor not squareTensor sizes were incompatibleTensor is not square!", error.what());
    EXPECT_EQ("Tensor not squareTensor sizes were incompatibleTensor is not square!", error.reason);
}
