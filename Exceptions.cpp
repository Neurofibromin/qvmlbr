/**
\file Exceptions.cpp
 \brief Contains what() function implementations.
 */

#include "Exceptions.h"

// MatrixException implementations
const char * MatrixException::MatrixError::what() const noexcept {
    return reason.c_str();
}

const char * MatrixException::indexError::what() const noexcept {
    return MatrixError::what();
}

const char * MatrixException::rowIndexError::what() const noexcept {
    return indexError::what();
}

const char * MatrixException::colIndexError::what() const noexcept {
    return indexError::what();
}

const char* MatrixException::IncompatibleMatrixSize::what() const noexcept {
    return MatrixError::what();
}

const char* MatrixException::NotSquareMatrix::what() const noexcept {
    return IncompatibleMatrixSize::what();
}

const char* MatrixException::MatrixDeterminantNotNull::what() const noexcept {
    return MatrixError::what();
}

const char* MatrixException::MatrixDeterminantNull::what() const noexcept {
    return MatrixError::what();
}

const char* MatrixException::SingularMatrix::what() const noexcept {
    return MatrixError::what();
}

// GraphException implementations
char const * GraphException::GraphError::what() const noexcept {
    return reason.c_str();
}

char const * GraphException::IncompatibleGraphRepresentation::what() const noexcept {
    return GraphError::what();
}

char const * GraphException::AsymetricGraph::what() const noexcept {
    return GraphError::what();
}

// VectorExceptions implementations
char const * VectorExceptions::VectorIndexOutOfRange::what() const noexcept {
    return VectorError::what();
}

char const * VectorExceptions::VectorEmpty::what() const noexcept {
    return VectorError::what();
}

char const * VectorExceptions::IncompatibleVectorSizes::what() const noexcept {
    return VectorError::what();
}

// IteratorExceptions implementations
char const * IteratorExceptions::IteratorOutOfRange::what() const noexcept {
    return IteratorError::what();
}

// TensorException implementations
const char * TensorException::TensorError::what() const noexcept {
    return reason.c_str();
}

const char * TensorException::indexError::what() const noexcept {
    return TensorError::what();
}

const char * TensorException::rowIndexError::what() const noexcept {
    return indexError::what();
}

const char * TensorException::colIndexError::what() const noexcept {
    return indexError::what();
}

const char * TensorException::IncompatibleTensorSize::what() const noexcept {
    return TensorError::what();
}

const char * TensorException::NotSquareTensor::what() const noexcept {
    return IncompatibleTensorSize::what();
}

// QueueException implementations
char const* QueueExceptions::QueueIndexOutOfRange::what() const noexcept {
    return QueueError::what();
}
char const* QueueExceptions::QueueEmpty::what() const noexcept {
    return QueueError::what();
}
char const* QueueExceptions::QueueFull::what() const noexcept {
    return QueueError::what();
}