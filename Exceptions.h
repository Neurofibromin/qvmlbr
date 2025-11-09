/**
* @file Exceptions.h
 * @brief Defines exception classes for matrix, graph, and vector operations.
 */
#ifndef QVMLBR_EXCEPTIONS_H
#define QVMLBR_EXCEPTIONS_H

#include <stdexcept>
#include <exception>
#include <sstream>

namespace MatrixException {
    /**
     * @brief Base class for matrix-related exceptions.
     */
    struct MatrixError : public std::exception {
        /**
         * @brief Returns a description of the exception.
         * @return A C-style string describing the exception.
         */
        [[nodiscard]] const char * what() const noexcept override;// { return reason.c_str(); }

        /**
         * @brief Constructs a MatrixError with a given reason.
         * @param r The reason for the exception.
         */
        explicit MatrixError(std::string r) : reason(std::move(r)) {}

        /**
         * @brief The reason for the exception.
         */
        std::string reason;

        /**
         * @brief Virtual destructor.
         */
        ~MatrixError() override = default;
    };

    /**
     * @brief Exception thrown when an invalid index is accessed in a matrix.
     */
    struct indexError : public MatrixError, public std::out_of_range {
        /**
         * @brief Constructs an indexError with a given index and reason.
         * @param i The invalid index.
         * @param r The reason for the exception.
         */
        explicit indexError(const int i, const char* r = "Bad index") : MatrixError(r), out_of_range(r), index(i) {
            std::ostringstream os;
            os << index;
            reason += ", index = ";
            reason += os.str();
        }

        [[nodiscard]] const char * what() const noexcept override;

        /**
         * @brief Virtual destructor.
         */
        ~indexError() override = default;

        /**
         * @brief The invalid index.
         */
        int index;
    };

    /**
     * @brief Exception thrown when an invalid row index is accessed in a matrix.
     */
    struct rowIndexError : public indexError {

        [[nodiscard]] const char * what() const noexcept override;
        /**
         * @brief Constructs a rowIndexError with a given row index.
         * @param i The invalid row index.
         */
        explicit rowIndexError(const int i) : indexError(i, "Bad row index") {}
    };

    /**
     * @brief Exception thrown when an invalid column index is accessed in a matrix.
     */
    struct colIndexError : public indexError {

        [[nodiscard]] const char * what() const noexcept override;
        /**
         * @brief Constructs a colIndexError with a given column index.
         * @param i The invalid column index.
         */
        explicit colIndexError(const int i) : indexError(i, "Bad col index") {}
    };

    /**
     * @brief Exception thrown when matrix sizes are incompatible for an operation.
     */
    struct IncompatibleMatrixSize : public MatrixError, std::domain_error {
        /**
         * @brief Constructs an IncompatibleMatrixSize with a given reason.
         * @param r The reason for the exception.
         */
        explicit IncompatibleMatrixSize(const std::string& r) : MatrixError(r), std::domain_error(r) {
            reason += std::string("Matrix sizes were incompatible");
        }

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when a matrix is not square for an operation that requires it.
     */
    struct NotSquareMatrix : public IncompatibleMatrixSize {
        /**
         * @brief Constructs a NotSquareMatrix with a given reason.
         * @param r The reason for the exception.
         */
        explicit NotSquareMatrix(const std::string& r) : IncompatibleMatrixSize(r) {
            reason += std::string("Matrix is not square!");
        }

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when the determinant of a matrix is not null for an operation that requires it.
     */
    struct MatrixDeterminantNotNull : public MatrixError, public std::invalid_argument {
        /**
         * @brief Constructs a MatrixDeterminantNotNull with a given reason.
         * @param r The reason for the exception.
         */
        explicit MatrixDeterminantNotNull(const std::string& r) : MatrixError(r), std::invalid_argument(r) {
            reason += std::string("The determinant of the matrix is not null!");
        }

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when the determinant of a matrix is null for an operation that requires it.
     */
    struct MatrixDeterminantNull : public MatrixError, public std::invalid_argument {
        /**
         * @brief Constructs a MatrixDeterminantNull with a given reason.
         * @param r The reason for the exception.
         */
        explicit MatrixDeterminantNull(const std::string& r) : MatrixError(r), std::invalid_argument(r) {
            reason += std::string("The determinant of the matrix is null!");
        }

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when a matrix is singular.
     */
    struct SingularMatrix : public MatrixError {
        /**
         * @brief Constructs a SingularMatrix with a given reason.
         * @param r The reason for the exception.
         */
        explicit SingularMatrix(const std::string& r) : MatrixError(r) {
            reason += std::string("The determinant of the matrix is null!");
        }

        [[nodiscard]] const char * what() const noexcept override;
    };
}

namespace GraphException {
    /**
     * @brief Base class for graph-related exceptions.
     */
    struct GraphError : public std::exception {
        /**
         * @brief Returns a description of the exception.
         * @return A C-style string describing the exception.
         */
        [[nodiscard]] const char * what() const noexcept override;// { return reason.c_str(); }

        /**
         * @brief Constructs a GraphError with a given reason.
         * @param r The reason for the exception.
         */
        explicit GraphError(std::string r) : reason(std::move(r)) {}

        /**
         * @brief The reason for the exception.
         */
        std::string reason;

        /**
         * @brief Virtual destructor.
         */
        ~GraphError() override = default;
    };

    /**
     * @brief Exception thrown when a graph representation is incompatible with a feature.
     */
    struct IncompatibleGraphRepresentation : public GraphError, public std::logic_error {
        /**
         * @brief Constructs an IncompatibleGraphRepresentation with a given reason.
         * @param r The reason for the exception.
         */
        explicit IncompatibleGraphRepresentation(const std::string& r) : GraphError(r), std::logic_error(r) {
            reason += std::string(" Graph representation not compatible with feature!");
        }

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
 * @brief Exception thrown when a graph is not symmetric and it should be.
 */
    struct AsymetricGraph : public GraphError, public std::logic_error {
        /**
         * @brief Constructs an AssymetricGraph with a given reason.
         * @param r The reason for the exception.
         */
        explicit AsymetricGraph(const std::string& r) : GraphError(r), std::logic_error(r) {
            reason += std::string(" Graph is not symmetric, which is required for the feature!");
        }

        [[nodiscard]] const char * what() const noexcept override;
    };
}

namespace VectorExceptions {
    /**
     * @brief Base class for vector-related exceptions.
     */
    struct VectorError : public std::exception {
        /**
         * @brief Returns a description of the exception.
         * @return A C-style string describing the exception.
         */
        [[nodiscard]] const char* what() const noexcept override { return reason.c_str(); }

        /**
         * @brief Constructs a VectorError with a given reason.
         * @param r The reason for the exception.
         */
        explicit VectorError(std::string r) : reason(std::move(r)) {}

        /**
         * @brief The reason for the exception.
         */
        std::string reason;

        /**
         * @brief Virtual destructor.
         */
        ~VectorError() override = default;
    };

    /**
     * @brief Exception thrown when an index is out of range for a vector.
     */
    struct VectorIndexOutOfRange : public VectorError, public std::out_of_range {
        /**
         * @brief Constructs a VectorIndexOutOfRange with a given index and size.
         * @param index The invalid index.
         * @param size The size of the vector.
         */
        explicit VectorIndexOutOfRange(const std::size_t index, const std::size_t size) : VectorError("Vector index out of range"), std::out_of_range("Vector index out of range") {
            std::ostringstream os;
            os << "Index: " << index << ", Vector size: " << size;
            reason += os.str();
        }

        explicit VectorIndexOutOfRange(std::string r) : VectorError("Vector index out of range" + r), std::out_of_range("Vector index out of range" + r) {}

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when an operation is performed on an empty vector.
     */
    struct VectorEmpty : public VectorError {
        /**
         * @brief Constructs a VectorEmpty with a given reason.
         * @param r The reason for the exception.
         */
        explicit VectorEmpty(const std::string& r = "Vector is empty") : VectorError(r) {}

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when vector sizes are incompatible for an operation.
     */
    struct IncompatibleVectorSizes : public VectorError, public std::invalid_argument {
        /**
         * @brief Constructs an IncompatibleVectorSizes with a given reason.
         * @param r The reason for the exception.
         */
        explicit IncompatibleVectorSizes(const std::string &r = "Vector sizes are incompatible")
                : VectorError(r), std::invalid_argument(r) {}

        [[nodiscard]] const char * what() const noexcept override;
    };
}

namespace IteratorExceptions {
    /**
     * @brief Base class for iterator-related exceptions.
     */
    struct IteratorError : public std::exception {
        /**
         * @brief Returns a description of the exception.
         * @return A C-style string describing the exception.
         */
        [[nodiscard]] const char* what() const noexcept override { return reason.c_str(); }

        /**
         * @brief Constructs a IteratorError with a given reason.
         * @param r The reason for the exception.
         */
        explicit IteratorError(std::string r) : reason(std::move(r)) {}

        /**
         * @brief The reason for the exception.
         */
        std::string reason;

        /**
         * @brief Virtual destructor.
         */
        ~IteratorError() override = default;
    };

    /**
     * @brief Exception thrown when an index is out of range for a iterator.
     */
    struct IteratorOutOfRange : public IteratorError, public std::out_of_range {
        explicit IteratorOutOfRange(std::string r) : IteratorError("Iterator index out of range" + r), std::out_of_range("Iterator index out of range" + r) {}

        [[nodiscard]] const char * what() const noexcept override;
    };
}

namespace TensorException {
    /**
     * @brief Base class for Tensor-related exceptions.
     */
    struct TensorError : public std::exception {
        /**
         * @brief Returns a description of the exception.
         * @return A C-style string describing the exception.
         */
        const char * what() const noexcept override;// { return reason.c_str(); }

        /**
         * @brief Constructs a TensorError with a given reason.
         * @param r The reason for the exception.
         */
        explicit TensorError(std::string r) : reason(std::move(r)) {}

        /**
         * @brief The reason for the exception.
         */
        std::string reason;

        /**
         * @brief Virtual destructor.
         */
        ~TensorError() override = default;
    };

    /**
     * @brief Exception thrown when an invalid index is accessed in a Tensor.
     */
    struct indexError : public TensorError, public std::out_of_range {
        /**
         * @brief Constructs an indexError with a given index and reason.
         * @param i The invalid index.
         * @param r The reason for the exception.
         */
        explicit indexError(const int i, const char* r = "Bad index") : TensorError(r), out_of_range(r), index(i) {
            std::ostringstream os;
            os << index;
            reason += ", index = ";
            reason += os.str();
        }

        const char * what() const noexcept override;

        /**
         * @brief Virtual destructor.
         */
        ~indexError() override = default;

        /**
         * @brief The invalid index.
         */
        int index;
    };

    /**
     * @brief Exception thrown when an invalid row index is accessed in a Tensor.
     */
    struct rowIndexError : public indexError {
        /**
         * @brief Constructs a rowIndexError with a given row index.
         * @param i The invalid row index.
         */
        explicit rowIndexError(const int i) : indexError(i, "Bad row index") {}

        const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when an invalid column index is accessed in a Tensor.
     */
    struct colIndexError : public indexError {
        /**
         * @brief Constructs a colIndexError with a given column index.
         * @param i The invalid column index.
         */
        explicit colIndexError(const int i) : indexError(i, "Bad col index") {}

        const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when Tensor sizes are incompatible for an operation.
     */
    struct IncompatibleTensorSize : public TensorError, std::domain_error {
        /**
         * @brief Constructs an IncompatibleTensorSize with a given reason.
         * @param r The reason for the exception.
         */
        explicit IncompatibleTensorSize(const std::string& r) : TensorError(r), std::domain_error(r) {
            reason += std::string("Tensor sizes were incompatible");
        }

        const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when a Tensor is not square for an operation that requires it.
     */
    struct NotSquareTensor : public IncompatibleTensorSize {
        /**
         * @brief Constructs a NotSquareTensor with a given reason.
         * @param r The reason for the exception.
         */
        explicit NotSquareTensor(const std::string& r) : IncompatibleTensorSize(r) {
            reason += std::string("Tensor is not square!");
        }

        const char * what() const noexcept override;
    };
}

namespace QueueExceptions {
    /**
     * @brief Base class for Queue-related exceptions.
     */
    struct QueueError : public std::exception {
        /**
         * @brief Returns a description of the exception.
         * @return A C-style string describing the exception.
         */
        [[nodiscard]] const char* what() const noexcept override { return reason.c_str(); }

        /**
         * @brief Constructs a QueueError with a given reason.
         * @param r The reason for the exception.
         */
        explicit QueueError(std::string r) : reason(std::move(r)) {}

        /**
         * @brief The reason for the exception.
         */
        std::string reason;

        /**
         * @brief Virtual destructor.
         */
        ~QueueError() override = default;
    };

    /**
     * @brief Exception thrown when an index is out of range for a Queue.
     */
    struct QueueIndexOutOfRange : public QueueError, public std::out_of_range {
        /**
         * @brief Constructs a QueueIndexOutOfRange with a given index and size.
         * @param index The invalid index.
         * @param size The size of the Queue.
         */
        explicit QueueIndexOutOfRange(const std::size_t index, const std::size_t size) : QueueError("Queue index out of range"), std::out_of_range("Queue index out of range") {
            std::ostringstream os;
            os << "Index: " << index << ", Queue size: " << size;
            reason += os.str();
        }

        [[nodiscard]] const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when an operation is performed on an empty Queue.
     */
    struct QueueEmpty : public QueueError {
        /**
         * @brief Constructs a QueueEmpty with a given reason.
         * @param r The reason for the exception.
         */
        explicit QueueEmpty(const std::string& r = "Queue is empty") : QueueError(r) {}

        const char * what() const noexcept override;
    };

    /**
     * @brief Exception thrown when Queue full.
     */
    struct QueueFull : public QueueError, public std::logic_error {
        /**
         * @brief Constructs an IncompatibleQueueSizes with a given reason.
         * @param r The reason for the exception.
         */
        explicit QueueFull(const std::string &r = "Queue full")
                : QueueError(r), std::logic_error(r) {}

        const char * what() const noexcept override;
    };
}

#endif //QVMLBR_EXCEPTIONS_H
