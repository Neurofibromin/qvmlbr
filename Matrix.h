/**
 * @file Matrix.h
 * @brief Defines the Matrix class for handling matrices of generic types.
 *
 * This header file provides a template class `Matrix` that allows for the creation and manipulation of matrices.
 * It supports various constructors, copy and move semantics, and basic matrix operations.
 */
#ifndef QVMLBR_MATRIX_H
#define QVMLBR_MATRIX_H

#include <initializer_list>
#include <cstring>
#include <memory>
#include <sstream>
#include <utility>
#include <random>
#include <algorithm>
#include <execution>
#include <cstddef>
#include <numeric>
#include "Vector.h"
#include "Exceptions.h"
#include "Concepts.h"
#include "Pair.h"
#include "Fraction.h"


/**
 * @brief A template class representing a matrix.
 *
 * This class provides functionalities for creating, manipulating, and performing operations on matrices.
 * It uses a `std::unique_ptr` to manage the underlying data buffer.
 *
 * @tparam T The type of elements stored in the matrix.
 */
template <std::default_initializable T> class Matrix {
private:
protected:
    std::size_t width;  ///< The width of the matrix.
    std::size_t height; ///< The height of the matrix.
    std::unique_ptr<T[]> buffer; ///< The buffer holding the matrix elements.

    /**
     * @brief Destructive, deletes the content of the matrix
     *
     * @param new_height The desired height of the matrix to resize to.
     * @param new_width The desired width of the matrix to resize to.
     */
    void _resize(const std::size_t new_height, const std::size_t new_width){
        buffer.reset(new T[new_height*new_width]);
        width = new_width;
        height = new_height;
    }

    [[nodiscard]] T* begin() {
        return buffer.get();
    }

    [[nodiscard]] T* begin(const std::size_t rowindex) {
        return buffer.get() + rowindex*width;
    }

    [[nodiscard]] T* end() {
        return buffer.get() + width*height;
    }

    [[nodiscard]] const T* begin(const std::size_t rowindex) const {
        return buffer.get() + rowindex*width;
    }

    [[nodiscard]] const T* begin() const {
        return buffer.get();
    }

    [[nodiscard]] const T* end() const {
        return buffer.get() + width*height;
    }

public:
    explicit Matrix() { //0 arg constructor
        buffer = nullptr;
        height = width = 0;
    }

    explicit Matrix(const std::size_t l_height, const std::size_t l_width) : width(l_width), height(l_height) {
        if (l_height == 0 || l_width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot construct matrix of 0 width or height!");
        buffer = std::make_unique<T[]>(l_width*l_height);
    }

    /**
     * @brief Constructor that initializes a matrix from a Vector and a size Vector.
     *
     * @param l The Vector containing the matrix data.
     * @param size The Vector specifying the width and height of the matrix.
     * @throws std::invalid_argument If the size Vector does not have a length of 2.
     * @throws MatrixException::indexError If the length of the data Vector does not match the size specified.
     */
    Matrix(Vector<T>& l, const Vector<std::size_t>& size) {
        if (size.len() != 2)
            throw std::invalid_argument("Matrices can only be initialized with size vectors of 2 length.");
        height = size[0];
        width = size[1];
        if (height == 0 || width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot construct matrix of 0 width or height!");
        if (l.len() != width * height)
            throw MatrixException::indexError(width*height, "Matrix NxM can only be created from vector of N*M length!");
        std::size_t element_count;
        buffer.reset(l.rob(element_count)); //steals the data from the vector!
    }

    /**
     * @brief Constructor that initializes a matrix from a Vector and explicit width and height.
     *
     * @param l The Vector containing the matrix data.
     * @param l_width The width of the matrix.
     * @param l_height The height of the matrix.
     * @throws MatrixException::indexError If the length of the data Vector does not match the specified size.
     */
    Matrix(Vector<T>& l, const std::size_t l_height, const std::size_t l_width) : width(l_width), height(l_height) {
        if (l_height == 0 || l_width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot construct matrix of 0 width or height!");
        if (l.len() != width * height)
            throw MatrixException::indexError(width*height, "Matrix NxM can only be created from vector of N*M length!");
        std::size_t element_count;
        buffer.reset(l.rob(element_count)); //steals the data from the vector!
    }

    /**
     * @brief Constructor that initializes a matrix from a const Vector and a size Vector.
     *
     * @param l The const Vector containing the matrix data.
     * @param size The const Vector specifying the width and height of the matrix.
     * @throws std::invalid_argument If the size Vector does not have a length of 2.
     */
    Matrix(const Vector<T>& l, const Vector<std::size_t>& size) {
        if (size.len() != 2)
            throw std::invalid_argument("Matrices can only be initialized with size vectors of 2 length.");
        buffer = std::make_unique<T[]>(l.len());
        int i = 0;
        std::copy(std::execution::par_unseq, l.begin(), l.end(), buffer.get());
        height = size[0];
        width = size[1];
        if (height == 0 || width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot construct matrix of 0 width or height!");
    }

    /**
     * @brief Constructor that initializes a matrix from a const Vector and explicit width and height.
     *
     * @param l The const Vector containing the matrix data.
     * @param l_width The width of the matrix.
     * @param l_height The height of the matrix.
     */
    Matrix(const Vector<T>& l, const std::size_t l_height, const std::size_t l_width) : width(l_width), height(l_height) {
        if (l_height == 0 || l_width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot construct matrix of 0 width or height!");
        const std::size_t element_count = l_height * l_width;
        buffer = std::make_unique<T[]>(element_count);
        int i = 0;
        std::copy(std::execution::par_unseq, l.begin(), l.end(), buffer.get());
    }

    /**
     * @brief Move constructor that initializes a matrix from a rvalue Vector and explicit width and height.
     *
     * @param l The rvalue Vector containing the matrix data.
     * @param l_width The width of the matrix.
     * @param l_height The height of the matrix.
     * @throws MatrixException::indexError If the length of the data Vector does not match the specified size.
     */
    Matrix(Vector<T>&& l, const std::size_t l_height, const std::size_t l_width) noexcept : width(l_width), height(l_height) {
        if (l_height == 0 || l_width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot construct matrix of 0 width or height!");
        if (l.len() != width * height)
            throw MatrixException::indexError(width*height, "Matrix NxM can only be created from vector of N*M length!");
        std::size_t element_count;
        buffer.reset(l.rob(element_count)); //steals the data from the vector!
    }

    /**
     * @brief Default destructor.
     */
    ~Matrix() = default;

    /**
     * @brief Copy constructor
     * @param other The matrix to copy from.
     */
    Matrix(const Matrix<T>& other) : width(other.width), height(other.height) { //
        buffer.reset(new T[other.width*other.height]); //unique pointer should always resize
        std::copy(std::execution::par_unseq, other.buffer.get(), other.buffer.get() + width*height, buffer.get()); //copy instead of memcpy
    }

    /**
     * @brief Move constructor.
     *
     * @param other The Matrix to move from.
     */
    Matrix(Matrix<T>&& other) noexcept : Matrix<T>() {
        swap(*this, other);
    }

    /**
     * @brief Copy assignment operator (copy and swap idiom).
     *
     * @param other The matrix to copy from.
     * @return A reference to the assigned matrix.
     */
    Matrix<T>& operator=(const Matrix<T>& other) {
        Matrix<T> temp(other);
        swap(*this, temp);
        return *this;
    }

    /**
     * @brief Move assignment operator.
     *
     * @param other The matrix to move from.
     * @return A reference to the assigned matrix.
     */
    Matrix<T>& operator=(Matrix<T>&& other) noexcept {
        if (this != &other) [[likely]] {
            width = other.width;
            height = other.height;
            buffer = std::move(other.buffer);
        }
        return *this;
    }

    /**
     * @brief Swaps the contents of two matrices.
     *
     * @param one The first matrix.
     * @param other The second matrix.
     * @note This is a friend function to allow efficient swapping of private members.
     * @see https://stackoverflow.com/questions/5695548/public-friend-swap-member-function
     */
    friend void swap(Matrix<T>& one, Matrix<T>& other) noexcept {
        using std::swap;
        swap(one.width, other.width);
        swap(one.height, other.height);
        swap(one.buffer, other.buffer);
    }

    /**
     * @brief Access element at specified indices (mutable).
     *
     * @param index_x The row index.
     * @param index_y The column index.
     * @return A reference to the element at the specified indices.
     */
    T& operator[](const std::size_t index_x, const std::size_t index_y) noexcept {
        return buffer[index_x * width + index_y];
    }

    /**
     * @brief Access element at specified indices (const).
     *
     * @param index_x The row index.
     * @param index_y The column index.
     * @return A const reference to the element at the specified indices.
     */
    const T& operator[](const std::size_t index_x, const std::size_t index_y) const noexcept {
        return buffer[index_x * width + index_y];
    }

    /**
     * @brief Access element at specified row and column (const).
     *
     * @param row The row index.
     * @param col The column index.
     * @return A const reference to the element at the specified row and column.
     * @throws MatrixException::rowIndexError if row is out of bounds.
     * @throws MatrixException::colIndexError if column is out of bounds.
     */
    const T& at(const std::size_t row, const std::size_t col) const {
        if (row >= height)
            throw MatrixException::rowIndexError(row);
        if (col >= width)
            throw MatrixException::colIndexError(col);
        return buffer[row * width + col];
    }

    bool operator==(const Matrix<T>& other) const {
        return width == other.width &&
               height == other.height &&
               std::equal(begin(), end(), other.begin());

    }

    /**
     * @brief Adds two matrices.
     *
     * @param other The matrix to add.
     * @return A new matrix containing the sum.
     * @throws MatrixException::IncompatibleMatrixSize if matrix dimensions are not equal.
     */
    Matrix<T> operator+(const Matrix<T>& other) const requires Sum_available<T> {
        if (other.width != width || other.height != height)
            throw MatrixException::IncompatibleMatrixSize("Matrix sum only possible if matrix dimensions are equal!");
        Matrix result{ *this };
        auto* result_begin = result.buffer.get();
        auto* result_end = result_begin + width * height;
        auto* other_begin = other.buffer.get();

        if (width > 20 && other.height > 20) {
            std::transform(
                std::execution::par_unseq,         // parallel execution policy
                result_begin,
                result_end,
                other_begin,
                result_begin,
                std::plus<>()                // element-wise addition
            );
        } else {
            for (; result_begin != result_end; ++result_begin, ++other_begin) [[likely]] {
                *result_begin += *other_begin;
            }
        }
        return result;
    }

    /**
     * @brief Multiplies two matrices.
     *
     * @param other The matrix to multiply.
     * @return A new matrix containing the product.
     * @throws MatrixException::IncompatibleMatrixSize if matrix dimensions are incompatible.
     */
    Matrix<T> operator*(const Matrix<T>& other) const requires Product_available<T> {
        if (width != other.height)
            throw MatrixException::IncompatibleMatrixSize("Matrix multiplication requires matching width to height!");
        Matrix<T> result {height, other.width};
        if (width > 20 && other.height > 20) {
            // Precompute all (i, j) index pairs to parallelize
            Vector<Pair<std::size_t, std::size_t>> indices;
            indices.reserve(height * other.width);
            for (std::size_t i = 0; i < height; ++i) {
                for (std::size_t j = 0; j < other.width; ++j) {
                    indices.push_back({i, j});
                }
            }
            std::for_each(
                std::execution::par_unseq,
                indices.begin(),
                indices.end(),
                [&](const Pair<std::size_t, std::size_t>& index) {
                    const auto [i, j] = index;
                    T temp{}; // Value initialized

                    auto it = buffer.get() + i * width;
                    auto od = it + width;

                    for (int k = 0; it != od; ++k, ++it) {
                        temp += (*it) * other[k, j];
                    }

                    result[i, j] = std::move(temp);
                }
            );
        }
        else {
            for (std::size_t i = 0; i < result.height; ++i) [[likely]] {
                for (std::size_t j = 0; j < result.width; ++j) [[likely]] {
                    result[i,j] = [=, this] () {
                        T temp {}; //Value initialization, not zero initialization in some cases
                        auto it = buffer.get()+i*width;
                        auto od = it+width;
                        for (int k = 0; it != od; ++k, ++it) {
                            temp += (*it)*other[k, j];
                        }
                        return temp;
                    } ();
                }
            }
        }
        return result;
    }

    /**
     * @brief Transposes the matrix.
     *
     * This function creates a new matrix where the rows and columns of the original matrix are swapped.
     *
     * @return A new Matrix object representing the transposed matrix.
     */
    Matrix<T> Transpose() const {
        Matrix<T> result{width, height};

        if (width > 20 && height > 20) {
            // Generate all (i, j) index pairs from the original matrix
            Vector<Pair<std::size_t, std::size_t>> indices;
            indices.reserve(height * width);
            for (std::size_t i = 0; i < height; ++i) {
                for (std::size_t j = 0; j < width; ++j) {
                    indices.push_back({i, j});
                }
            }
            std::for_each(
                std::execution::par_unseq,
                indices.begin(),
                indices.end(),
                [&](const Pair<std::size_t, std::size_t>& index) {
                    const auto [i, j] = index;
                    result[j, i] = buffer[i * width + j];
                }
            );
        } else {
            for (std::size_t i = 0; i < height; ++i) [[likely]] {
                for (std::size_t j = 0; j < width; ++j) [[likely]] {
                    result[j,i] = buffer[i*width+j];
                }
            }
        }
        return result;
    }

    /**
     * @brief Flips the matrix by transposing it and swapping its dimensions.
     *
     * This function effectively transposes the matrix and then swaps its width and height,
     * resulting in a flipped matrix. The original matrix is modified in place.
     */
    void flip() {
        const std::size_t element_count = width * height;
        auto temp = new T[element_count];
        for (std::size_t i = 0; i < height; ++i) [[likely]] {
            for (std::size_t j = 0; j < width; ++j) [[likely]] {
                temp[j*height+i] = buffer[i*width+j];
            }
        }
        buffer.reset(temp);
        using std::swap;
        swap(height, width);
    }

    /**
     * @brief Fills the matrix with desired value.
     */
    void fill(const T& value = static_cast<T>(0)) {
        std::for_each( std::execution::par_unseq, begin(), end(), [value](T& f) {f = value;});
    }

    /**
     * @brief Gets the total number of elements in the matrix.
     *
     * @return The element count.
     */
    [[nodiscard]] std::size_t ElementCount() const {
        return width * height;
    }

    /**
     * @brief Gets the dimensions of the matrix.
     *
     * @return A vector containing the width and height.
     */
    [[nodiscard]] Pair<std::size_t, std::size_t> dimensions() const {
        return Pair{width, height};
    }

    /**
     * @brief Gets the width of the matrix.
     *
     * @return The width.
     */
    [[nodiscard]] std::size_t Width() const {
        return width;
    }

    /**
     * @brief Gets the height of the matrix.
     *
     * @return The height.
     */
    [[nodiscard]] std::size_t Height() const {
        return height;
    }

    [[nodiscard]] bool Square() const {
        return width == height;
    }

    /**
     * @brief Returns the template parameter type of the Matrix.
     *
     * @return The type T.
     */
    using value_type = T;

    /**
     * @brief Generates a new random matrix of specified dimensions.
     *
     * This static function creates a `Matrix` object with the given height and width,
     * populating its elements with random values. The type of the elements depends
     * on the template parameter `T`.
     *
     * @tparam T The data type of the matrix elements. Must be an integral type,
     * a floating-point type, or a type that satisfies the `IsFraction` concept.
     * @param l_height The desired height of the matrix.
     * @param l_width The desired width of the matrix.
     * @param max_element_value The value every element should be smaller or equal than.
     * @return A new `Matrix` object with random elements.
     * @throws MatrixException::IncompatibleMatrixSize If either `l_height` or `l_width` is 0.
     *
     * @code
     * // Example usage:
     * Matrix<double> random_matrix = Matrix<double>::GetRandomMatrix(5, 3);
     * Matrix<int> random_int_matrix = Matrix<int>::GetRandomMatrix(2, 4);
     * @endcode
     */
    static Matrix<T> GetRandomMatrix(const std::size_t l_height, const std::size_t l_width, T max_element_value = 25) requires std::integral<T> || std::floating_point<T> || IsFraction<T>::value {
        if (l_height == 0 || l_width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot generate random matrix of 0 width or height!");
        Matrix<T> temp{l_height, l_width};
        std::random_device rd;
        std::mt19937 gen(rd());
        auto it = temp.buffer.get();
        auto ed = it+(l_width*l_height);
        if constexpr (std::is_floating_point_v<T>){
            std::uniform_real_distribution<> distrib(1.0, max_element_value);
            std::for_each( std::execution::par_unseq, it, ed, [&distrib, &gen] (T& item) {item = distrib(gen);});
        } else if constexpr (std::is_integral_v<T> || IsFraction<T>::value) {
            std::uniform_int_distribution<> distrib(1, static_cast<int>(max_element_value));
            std::for_each( std::execution::par_unseq, it, ed, [&distrib, &gen] (T& item) {item = distrib(gen);});
        }
        return temp;
    }

    /**
     * @brief Generates a new random matrix with random dimensions.
     *
     * This static function creates a `Matrix` object with both its height and width
     * determined randomly (between 1 and 20 inclusive), and its elements populated
     * with random values. The type of the elements depends on the template parameter `T`.
     *
     * @tparam T The data type of the matrix elements. Must be an integral type,
     * a floating-point type, or a type that satisfies the `IsFraction` concept.
     * @return A new `Matrix` object with random dimensions and random elements.
     *
     * @code
     * // Example usage:
     * Matrix<float> another_random_matrix = Matrix<float>::GetRandomMatrix();
     * @endcode
     */
    static Matrix<T> GetRandomMatrix(T max_element_value = 0){
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(1, 20);
        std::size_t a = distrib(gen);
        std::size_t b = distrib(gen);
        if (max_element_value == 0)
            max_element_value = distrib(gen);
        return GetRandomMatrix(a,b, max_element_value);
    }

    /**
     * @brief Randomizes the elements of the current matrix.
     *
     * This member function fills the existing elements of the matrix with new random
     * values. The range of the random values depends on the data type `T`.
     * For floating-point types, the values are between 1.0 and 255.0.
     * For integral types and types satisfying the `IsFraction` concept, the values
     * are between 1 and 255.
     *
     * @tparam T The data type of the matrix elements. Must be an integral type,
     * a floating-point type, or a type that satisfies the `IsFraction` concept.
     * @throws MatrixException::IncompatibleMatrixSize If the matrix has 0 width or height.
     *
     * @code
     * // Example usage:
     * Matrix<double> my_matrix(3, 3);
     * my_matrix.randomize(); // Fill my_matrix with random doubles.
     * @endcode
     */
    void randomize() requires std::integral<T> || std::floating_point<T> || IsFraction<T>::value {
        if (height == 0 || width == 0)
            throw MatrixException::IncompatibleMatrixSize("Cannot randomize matrix of 0 width or height!");
        std::random_device rd;
        std::mt19937 gen(rd());
        auto it = buffer.get();
        auto ed = it+(width*height);
        if constexpr (std::is_floating_point_v<T>){
            std::uniform_real_distribution<> distrib(1.0, 255.0);
            std::for_each( std::execution::par_unseq, it, ed, [&distrib, &gen] (T& item) {item = distrib(gen);});
        } else if constexpr (std::is_integral_v<T> || IsFraction<T>::value) {
            std::uniform_int_distribution<> distrib(1, 255);
            std::for_each( std::execution::par_unseq, it, ed, [&distrib, &gen] (T& item) {item = distrib(gen);});
        }
    }

    /**
     * @brief Creates and returns an identity matrix of the specified size.
     *
     * An identity matrix is a square matrix with ones on the main diagonal and zeros elsewhere.
     *
     * @param size The size of the identity matrix (number of rows and columns).
     * @return A Matrix object representing the identity matrix.
     */
    static Matrix<T> GetIdentityMatrix(const std::size_t size){
        Matrix<T> temp {size, size};
        temp.fill();
        for (std::size_t i = 0; i < size; ++i) {
            temp[i,i] = 1;
        }
        return temp;
    }

    /**
     * @brief Swaps two rows of the matrix.
     *
     * This function swaps the elements of the specified rows within the matrix.
     *
     * @param row1 The index of the first row to swap.
     * @param row2 The index of the second row to swap.
     * @throws MatrixException::indexError If either row index is out of bounds.
     */
    void swap_rows(const std::size_t row1, const std::size_t row2) {
        if (row1 >= height || row2 >= height)
            throw MatrixException::indexError(height, "Cannot access row larger than height!");
        if (row1 == row2) [[unlikely]]
            return;

        if (void *TempBuffer = std::aligned_alloc(alignof(T), sizeof(T) * width)) [[likely]] {
            try
            {
                auto dest_first = static_cast<T*>(TempBuffer);
                auto source_first = buffer.get()+row1*width;
                auto source_last = source_first + width;
                auto wsource_first = buffer.get()+row2*width;
                auto wsource_last = wsource_first + width;
                auto dest_last = std::uninitialized_copy( std::execution::par_unseq, source_first, source_last, dest_first);
                std::copy(std::execution::par_unseq, wsource_first, wsource_last, source_first);
                std::copy(std::execution::par_unseq, dest_first, dest_last, wsource_first);
                std::destroy(std::execution::par_unseq, dest_first, dest_last);
            }
            catch (...) {}
            std::free(TempBuffer);
        }
    }

    /**
     * @brief Swaps two columns of the matrix.
     *
     * This function swaps the elements of the specified columns within the matrix.
     *
     * @param col1 The index of the first column to swap.
     * @param col2 The index of the second column to swap.
     * @throws MatrixException::indexError If either column index is out of bounds.
     */
    void swap_columns(const std::size_t col1, const std::size_t col2) {
        if (col1 >= width || col2 >= width)
            throw MatrixException::indexError(height, "Cannot access row larger than height!");
        if (col1==col2) [[unlikely]] {
            return;
        }
        for (std::size_t i = 0; i < height; ++i) [[likely]] {
            T temp {buffer[i*width+col1]};
            buffer[i*width+col1] = buffer[i*width+col2];
            buffer[i*width+col2] = temp;
        }
    }

    /**
     * @brief Adds a multiple of one row to another row.
     *
     * This function adds `lambda` times the elements of the `source` row to the corresponding elements of the `destination` row.
     *
     * @param source The index of the row to add (source).
     * @param destination The index of the row to add to (destination).
     * @param lambda The multiplier for the source row (default is 1).
     * @throws MatrixException::indexError If either row index is out of bounds.
     */
    void add_row_to_row(const std::size_t source, const std::size_t destination, const int lambda = 1) requires Sum_available<T> && Multipliable<T> {
        if (source >= height || destination >= height)
            throw MatrixException::indexError(height, "Cannot access row larger than height!");
        if (source==destination) [[unlikely]] {
            return;
        }
        auto source_begin = buffer.get() + source * width;
        auto source_end = source_begin + width;
        auto destination_begin = buffer.get() + destination * width;
        auto destination_end = destination_begin + width;

        /*if (lambda == 1) [[likely]] {
            for (; source_begin != source_end; ++source_begin, ++destination_begin) [[likely]] {
                *destination_begin += *source_begin;
            }
        } else {
            for (; source_begin != source_end; ++source_begin, ++destination_begin) {
                *destination_begin += (*source_begin)*lambda;
            }
        }*/

        if (lambda == 1) [[likely]] {
            std::transform(
                std::execution::par_unseq,
                source_begin,
                source_end,
                destination_begin,
                destination_begin,
                std::plus<>()
            );
        } else {
            std::transform(
                std::execution::par_unseq,
                source_begin,
                source_end,
                destination_begin,
                destination_begin,
                [&lambda](const T& source_val, const T& dest_val) {
                    return dest_val + source_val * lambda;
                }
            );
        }
    }

    /**
     * @brief Multiplies all elements of a row by a scalar.
     *
     * This function multiplies each element in the specified row by the given scalar `lambda`.
     *
     * @param row The index of the row to multiply.
     * @param lambda The scalar multiplier.
     * @throws MatrixException::indexError If the row index is out of bounds.
     */
    void multiply_row_by_number(const std::size_t row, const long lambda) requires std::integral<T> || std::floating_point<T> {
        if (row >= height)
            throw MatrixException::indexError(height, "Cannot access row larger than height!");
        auto it = buffer.get() + row * width;
        auto ed = it + width;
        std::for_each(std::execution::par_unseq, it, ed, [&lambda] (T& item) {item *= lambda;});
        /*for (; it != ed; ++it) [[likely]] {
            *it *= lambda;
        }*/
    }

    /**
     * @brief Multiplies all elements of a row by a scalar (double).
     *
     * This function multiplies each element in the specified row by the given scalar `lambda` (double).
     *
     * @param row The index of the row to multiply.
     * @param lambda The scalar multiplier (double).
     * @throws MatrixException::indexError If the row index is out of bounds.
     */
    void multiply_row_by_number(const std::size_t row, const double lambda) requires std::floating_point<T> {
        if (row >= height)
            throw MatrixException::indexError(height, "Cannot access row larger than height!");
        auto it = buffer.get() + row * width;
        auto ed = it + width;
        std::transform(std::execution::par_unseq, it, ed, it, [&lambda] (T& item) {return item * static_cast<T>(lambda);});
        /*for (; it != ed; ++it) [[likely]] {
            *it *= lambda;
        }*/
    }



    /**
     * @brief Multiplies all elements of a row by a scalar (fraction).
     *
     * This function multiplies each element in the specified row by the given scalar `lambda` (fraction).
     *
     * @param row The index of the row to multiply.
     * @param lambda The scalar multiplier (fraction).
     * @throws MatrixException::indexError If the row index is out of bounds.
     */
    void multiply_row_by_number(const std::size_t row, const T lambda) requires IsFraction<T>::value  {
        if (row >= height)
            throw MatrixException::indexError(height, "Cannot access row larger than height!");
        auto it = buffer.get() + row * width;
        auto ed = it + width;
        std::for_each(std::execution::par_unseq, it, ed, [&lambda] (T& item) {item *= lambda;});
        /*for (; it != ed; ++it) [[likely]] {
            *it *= lambda;
        }*/
    }

    /**
     * @brief Multiplies all elements of a column by a scalar (long).
     *
     * @deprecated Slow! Consider optimizing.
     *
     * This function multiplies each element in the specified column by the given scalar `lambda` (long).
     *
     * @param col The index of the column to multiply.
     * @param lambda The scalar multiplier (long).
     * @throws MatrixException::indexError If the column index is out of bounds.
     */
    void multiply_column_by_number(const std::size_t col, const long lambda) requires ExactAritmetic<T> || std::floating_point<T> {
        if (col >= width)
            throw MatrixException::indexError(width, "Cannot access column larger than width!");
        for (std::size_t i = 0; i < height; ++i) {
            buffer[i*width + col] *= lambda;
        }
    }

    /**
     * @brief Multiplies all elements of a column by a scalar (double).
     *
     * @deprecated Slow! Consider optimizing.
     *
     * This function multiplies each element in the specified column by the given scalar `lambda` (double).
     *
     * @param col The index of the column to multiply.
     * @param lambda The scalar multiplier (double).
     * @throws MatrixException::indexError If the column index is out of bounds.
     */
    void multiply_column_by_number(const std::size_t col, const double lambda) requires std::floating_point<T> {
        if (col >= width)
            throw MatrixException::indexError(width, "Cannot access column larger than width!");
        for (std::size_t i = 0; i < height; ++i) {
            buffer[i*width + col] *= lambda;
        }
    }

    /**
     * @brief Raises the matrix to the power of a given exponent using fast exponentiation.
     *
     * This function computes the matrix raised to the power of `l_exponent` using the fast exponentiation algorithm.
     * It requires that the matrix be square.
     *
     * @param l_exponent The exponent to which the matrix is raised.
     * @return A new Matrix object representing the result of the exponentiation.
     * @throws MatrixException::NotSquareMatrix If the matrix is not square.
     */
    Matrix<T> pow(const std::size_t l_exponent) const requires Product_available<T> {
        std::size_t exponent = l_exponent;
        if (width != height)
            throw MatrixException::NotSquareMatrix("Pow only for square matrices!");
        if (exponent == 0) [[unlikely]]
            return Matrix<T>::GetIdentityMatrix(width);
        Matrix<T> result {*this};
        Matrix<T> helper = Matrix::GetIdentityMatrix(width);
        while(exponent > 1) [[likely]] {
            if (exponent % 2 == 1){
                Matrix<T> temp = result*helper;
                helper = temp;
                exponent--;
            }
            Matrix<T> temp = result*result;
            result = temp;
            exponent /= 2;
        }
        Matrix<T> temp = result*helper;
        result = temp;
        return result;
    }

    /**
     * @brief Computes the trace of the matrix.
     *
     * The trace of a square matrix is the sum of the elements on its main diagonal.
     *
     * @return The trace of the matrix.
     * @throws MatrixException::NotSquareMatrix If the matrix is not square.
     */
    T trace() const requires Sum_available<T> {
        if (width != height)
            throw MatrixException::NotSquareMatrix("Trace only for square matrices");
        T result = static_cast<T>(0);
        for (std::size_t i = 0; i < width; ++i) [[likely]] {
            result += buffer[i*width+i];
        }
        return result;
    }

    /**
     * @brief Augments the matrix with another matrix of the same height.
     *
     * This function creates a new matrix by appending the columns of the `other` matrix to the right side of the current matrix.
     * Both matrices must have the same height.
     *
     * @param other The matrix to augment with.
     * @return A new Matrix object representing the augmented matrix.
     * @throws MatrixException::IncompatibleMatrixSize If the matrices have different heights.
     */
    Matrix<T> Augment_with_matrix(const Matrix<T>& other) const {
        if (height != other.height)
            throw MatrixException::IncompatibleMatrixSize("Can only augment with matrix of same height!");
        Matrix<T> result{height, width+other.width};

         /*std::for_each solution
        const std::size_t this_width = width;
        const std::size_t other_width = other.width;
        const std::size_t result_width = result.width;

        auto* result_buffer_ptr = result.buffer.get();
        const auto* this_buffer_ptr = buffer.get();
        const auto* other_buffer_ptr = other.buffer.get();
        Vector<std::size_t> indices(result.height,0);
        std::iota(indices.begin(), indices.end(), 0);
        // Parallelize the loop over indices
        std::for_each(
            std::execution::par_unseq, // Parallel execution policy for the outer loop
            indices.begin(),
            indices.end(),
            [&](std::size_t i) {
                // Calculate pointers for the current row i
                auto* res_row_start = result_buffer_ptr + i * result_width;
                const auto* this_row_start = this_buffer_ptr + i * this_width;
                const auto* this_row_end = this_row_start + this_width;
                const auto* other_row_start = other_buffer_ptr + i * other_width;
                const auto* other_row_end = other_row_start + other_width;

                // Perform the copies for this row.
                // The STL should manage nested parallelism.
                std::copy(std::execution::par_unseq, other_row_start, other_row_end, std::copy(std::execution::par_unseq, this_row_start, this_row_end, res_row_start));
                // auto* mid_ptr = std::copy(std::execution::par_unseq, this_row_start, this_row_end, res_row_start);
                // std::copy(std::execution::par_unseq, other_row_start, other_row_end, mid_ptr);
            }
        );*/
/*
 * using omp, could be done with std::for_each (above)
 */
#pragma omp parallel for schedule(static) //everything should be shared: //default(none) shared(result, other, *this)
        for (std::size_t i = 0; i < height; ++i) [[likely]] {
            auto res_row_start = result.buffer.get()+i*result.width;
            auto this_row_start = buffer.get()+i*width;
            auto this_row_end = this_row_start + width;
            auto other_row_start = other.buffer.get()+i*other.width;
            auto other_row_end = other_row_start + other.width;
            std::copy(std::execution::par_unseq, other_row_start, other_row_end, std::copy(std::execution::par_unseq, this_row_start, this_row_end, res_row_start));
            /*auto mid = std::copy(this_row_start, this_row_end, res_row_start);
            std::copy(other_row_start, other_row_end, mid);*/
        }
        return result;
    }

    /**
     * @brief Augments the matrix with an identity matrix of the same height.
     *
     * This function creates a new matrix by appending an identity matrix of the same height to the right side of the current matrix.
     *
     * @return A new Matrix object representing the augmented matrix.
     */
    Matrix<T> Augment_with_identity() const {
        return Augment_with_matrix(Matrix<T>::GetIdentityMatrix(height));
    }

    /**
     * @brief Splits an augmented matrix into two matrices.
     *
     * This function splits an augmented matrix (created by `Augment_with_identity`) into two matrices: the original matrix and the appended identity matrix.
     * The matrix must have a width greater than its height.
     *
     * @return A Pair containing two Matrix objects: the left matrix (original) and the right matrix (identity).
     * @throws MatrixException::IncompatibleMatrixSize If the matrix width is less than or equal to its height.
     */
    Pair<Matrix<T>, Matrix<T>> Split_augmented() const {
        if (width <= height)
            throw MatrixException::IncompatibleMatrixSize("When splitting an augmented matrix an identity is taken from the right side, this cannot occur if matrix is not wider then it is tall!");
        Matrix<T> left {height, width-height};
        Matrix<T> right {height, height};
#pragma omp parallel for schedule(static)
        for (std::size_t i = 0; i < height; ++i) [[likely]] {
            auto this_row_start = buffer.get() + i*width;
            auto this_row_mid = this_row_start + left.width;
            auto this_row_end = this_row_mid + right.width;
            auto right_row_start = right.buffer.get()+i*right.width;
            auto left_row_start = left.buffer.get() + i*left.width;
            std::copy(std::execution::par_unseq, this_row_start, this_row_mid, left_row_start);
            std::copy(std::execution::par_unseq, this_row_mid, this_row_end, right_row_start);
        }
        Pair<Matrix<T>,Matrix<T>> result {left, right};
        return result;
    }

    Matrix<T> Add_new_row(const Vector<T>& new_row_items) const {
        if (width != new_row_items.len())
            throw MatrixException::IncompatibleMatrixSize("New row width must be equal to current matrix width!");
        Matrix<T> res (height+1, width);
        auto new_row_start = std::copy(std::execution::par_unseq, begin(), end(), res.begin());
        std::copy(std::execution::par_unseq, new_row_items.begin(), new_row_items.end(), new_row_start);
        return res;
    }

    Matrix<T> Add_new_column(const Vector<T>& new_column_items) const {
        const Matrix<T> temp {new_column_items, {new_column_items.len(), 1}};
        return Augment_with_matrix(temp);
    }

    //===============================================
    //           row echelon operations
    //===============================================

    /**
     * @brief Converts the matrix to row echelon form in-place and determines the sign of row permutations.
     *
     * This function modifies the matrix to its row echelon form. For a square matrix,
     * the determinant (up to a sign) will be located in the bottom-right element
     * after the transformation.
     *
     * The function also returns a boolean value representing the sign (parity of the
     * number of inversions) of the row permutations performed during the process:
     * - `true`: indicates a positive sign (+1), meaning an even number of row swaps.
     * - `false`: indicates a negative sign (-1), meaning an odd number of row swaps.
     *
     * Additionally, this function sets the provided `is_singular` boolean parameter.
     *
     *
     * @param is_singular A boolean reference that will be set to `true` if the matrix
     * is determined to be singular, and `false` otherwise.
     * @return `true` if the net sign of row permutations is positive (+1),
     * `false` if it's negative (-1).
     *
     * @tparam T The underlying scalar type of the matrix elements. Must satisfy either:
     * - `std::is_integral_v<T>` (integral types)
     * - `std::is_floating_point_v<T>` (floating-point types)
     * - `IsFraction<T>::value` (a type trait indicating a fraction type).
     *
     * @requires `std::is_integral_v<T> || std::is_floating_point_v<T> || IsFraction<T>::value`
     *
     * @note The matrix is modified in-place.
     * @note For integral types, the `row_echelon_bareiss` function is used.
     * @note For floating-point and fraction types, the `row_echelon_gaussian` function is used.
     * @note For non-square matrices, the concept of a determinant doesn't directly apply,
     * but singularity is still determined based on linear dependence indicated by zero rows
     * in the echelon form.
     */
    [[nodiscard]] bool
    row_echelon_form(bool& is_singular) requires std::is_integral_v<T> || std::is_floating_point_v<T> || IsFraction<T>::value {
        if constexpr (std::is_integral_v<T>) {
            return row_echelon_bareiss(is_singular);
        } else {
            return row_echelon_gaussian(is_singular);
        }
    }

    /**
     * @brief Converts the matrix to row echelon form using Gaussian elimination and determines the sign of row permutations.
     *
     * This function modifies the matrix in-place to its row echelon form using Gaussian elimination.
     * For a square matrix, the determinant (up to a sign) will be located in the
     * bottom-right element after the transformation.
     *
     * The function also returns a boolean value representing the sign (parity of the
     * number of inversions) of the row permutations performed during the process:
     * - `true`: indicates a positive sign (+1), meaning an even number of row swaps.
     * - `false`: indicates a negative sign (-1), meaning an odd number of row swaps.
     *
     * Additionally, this function sets the provided `is_singular` boolean parameter.
     *
     * @param is_singular A boolean reference that will be set to `true` if the matrix
     * is determined to be singular, and `false` otherwise.
     * @return `true` if the net sign of row permutations is positive (+1),
     * `false` if it's negative (-1).
     *
     * @tparam T The underlying scalar type of the matrix elements. Must satisfy either:
     * - `std::is_floating_point_v<T>` (floating-point types)
     * - `IsFraction<T>::value` (a type trait indicating a fraction type).
     *
     * @requires `std::is_floating_point_v<T> || IsFraction<T>::value`
     *
     * @throws MatrixException::IncompatibleMatrixSize If the matrix has zero height or zero width.
     *
     * @note The matrix is modified in-place.
     * @note This function uses Gaussian elimination to achieve row echelon form.
     * @note For non-square matrices, the concept of a determinant doesn't directly apply,
     * but singularity is still determined based on linear dependence.
     */
    bool row_echelon_gaussian(bool& is_singular) requires std::is_floating_point_v<T> || IsFraction<T>::value {
        if (height == 0 || width == 0) {
            throw MatrixException::IncompatibleMatrixSize("Size 0 not permitted for row echelon form!");
        }
        is_singular = false;
        bool sign = true;
        const std::size_t dim = std::min(height, width);
        std::size_t pivot_column = 0;
        std::size_t swap_row;
        for (std::size_t row = 0; row < dim; ++row) { //maybe only to dim-1??
            next_column:
            if (pivot_column == width) //finished the whole matrix, no more nonzero elements
                return sign;
            if (operator[](row, pivot_column) == 0) {
                swap_row = row;
                for (std::size_t j = row + 1; j < height; j++) {
                    if (operator[](j, pivot_column) != 0) {
                        swap_row = j;
                        break;
                    }
                }
                if (swap_row == row) { // Matrix is singular
                    is_singular = true;
                    ++pivot_column;
                    goto next_column;
                }
                else {
                    swap_rows(swap_row, row);
                    sign = !sign;
                }
            }
            T pivot = operator[](row, pivot_column);
            for (std::size_t l = row + 1; l < height; l++) {
                T factor = operator[](l, pivot_column) / pivot;
                for (std::size_t j = pivot_column; j < width; j++) {
                    operator[](l, j) = operator[](l, j) - factor * operator[](row, j);
                }
            }
            ++pivot_column;
        }
        return sign;
    }

    // returns the sign (parity of number of inversions in row permutation) true - +1 false - -1
    // the determinant will be in the lower right corner of the in-place modified matrix (if square)
    // also works on non-square matrices
    // if matrix is singular additional the parameter is set to true, otherwise false
    [[nodiscard]] bool row_echelon_bareiss(bool& is_singular) requires ExactAritmetic<T> {
        if (height == 0 || width == 0) {
            throw MatrixException::IncompatibleMatrixSize("Size 0 not permitted for row echelon form!");
        }
        is_singular = false;
        bool sign = true;
        T old_pivot = 1;
        const std::size_t dim = std::min(height, width);
        std::size_t pivot_column = 0;
        std::size_t swap_row;
        for (std::size_t row = 0; row < dim; row++) {
            next_column:
            if (pivot_column == width) //finished the whole matrix, no more nonzero elements
                return sign;
            if (operator[](row, pivot_column) == 0) {
                swap_row = row;
                for (std::size_t j = row + 1; j < height; j++) {
                    if (operator[](j, pivot_column) != 0) {
                        swap_row = j;
                        break;
                    }
                }
                if (swap_row == row) { // Matrix is singular
                    is_singular = true;
                    ++pivot_column;
                    goto next_column;
                }
                else {
                    swap_rows(swap_row, row);
                    sign = !sign;
                }
            }
            T pivot = operator[](row, pivot_column);
            for (std::size_t l = row + 1; l < height; l++) {
                T factor = operator[](l, pivot_column);
                for (std::size_t j = pivot_column; j < width; j++) {
                    T temp = pivot * operator[](l, j) - factor * operator[](row, j);
                    if (row != 0) {
                        temp /= old_pivot;
                    }
                    operator[](l, j) = temp;
                }
            }
            ++pivot_column;
            old_pivot = pivot;
        }
        return sign;
    }

   /**
     * @brief Converts the matrix to reduced row echelon form (diagonalization) in-place.
     *
     * This function modifies the matrix to a form where the leading coefficient
     * (the first non-zero number from the left, the pivot) of each
     * non-zero row is 1, and this pivot is the only non-zero entry in its column.
     * This is a partial reduction, aiming for diagonalization, not necessarily the
     * full reduced row echelon form.
     *
     * @tparam T The underlying scalar type of the matrix elements. Must satisfy either:
     * - `ExactAritmetic<T>` (concept for exact arithmetic types, e.g., integers, fractions)
     * - `std::is_floating_point_v<T>` (floating-point types).
     *
     * @requires `ExactAritmetic<T> || std::is_floating_point_v<T>`
     *
     * @note The matrix is modified in-place.
     */
    void
    reduced_row_echelon_form() requires ExactAritmetic<T> || std::is_floating_point_v<T> {
        if constexpr (std::is_integral_v<T>) {
            reduced_row_echelon_bareiss();
        } else {
            reduced_row_echelon_gaussian();
        }
    }

    /**
     * @brief Converts the matrix to a partially reduced row echelon form (diagonalization) using Gaussian elimination in-place.
     *
     * This function modifies the matrix using Gaussian elimination to achieve a form
     * where the pivot element in each row is the only non-zero entry in its column
     * within the rows processed so far. The leading coefficient (pivot) of each
     * non-zero row is not necessarily 1 after this process.
     *
     * @tparam T The underlying scalar type of the matrix elements. Must satisfy either:
     * - `std::is_floating_point_v<T>` (floating-point types)
     * - `IsFraction<T>::value` (a type trait indicating a fraction type).
     *
     * @requires `std::is_floating_point_v<T> || IsFraction<T>::value`
     *
     * @throws MatrixException::IncompatibleMatrixSize If the matrix has zero height or zero width.
     *
     * @note The matrix is modified in-place.
     * @note This function uses Gaussian elimination.
     */
    void reduced_row_echelon_gaussian() requires std::is_floating_point_v<T> || IsFraction<T>::value {
        if (height == 0 || width == 0) {
            throw MatrixException::IncompatibleMatrixSize("Size 0 not permitted for reduced row echelon form!");
        }
        bool sign = true;
        const std::size_t dim = std::min(height, width);
        std::size_t pivot_column = 0;
        std::size_t swap_row;
        for (std::size_t row = 0; row < dim; ++row) {
            next_column:
            if (pivot_column == width) //finished the whole matrix, no more nonzero elements
                return;
            if (operator[](row, pivot_column) == 0) {
                swap_row = row;
                for (std::size_t j = row + 1; j < height; j++) {
                    if (operator[](j, pivot_column) != 0) {
                        swap_row = j;
                        break;
                    }
                }
                if (swap_row == row) { // Matrix is singular
                    ++pivot_column;
                    goto next_column;
                }
                else {
                    swap_rows(swap_row, row);
                    sign = !sign;
                }
            }
            T pivot = operator[](row, pivot_column);
            for (std::size_t l = 0; l < height; l++) {
                if (l == row)
                    continue;
                T factor = operator[](l, pivot_column) / pivot;
                for (std::size_t j = pivot_column; j < width; j++) {
                    operator[](l, j) = operator[](l, j) - factor * operator[](row, j);
                }
            }
            ++pivot_column;
        }
    }

    /**
     * @brief Converts the matrix to a partially reduced row echelon form (diagonalization) using the Bareiss algorithm in-place.
     *
     * This function modifies the matrix using the Bareiss algorithm
     * to achieve a form where the pivot element in each row is the only non-zero entry
     * in its column within the rows processed so far. The leading coefficient (pivot)
     * of each non-zero row is not necessarily 1 after this process.
     *
     * @tparam T The underlying scalar type of the matrix elements. Must satisfy the
     * `ExactAritmetic<T>` concept (e.g., integers, fractions).
     *
     * @requires `ExactAritmetic<T>`
     *
     * @throws MatrixException::IncompatibleMatrixSize If the matrix has zero height or zero width.
     *
     * @note The matrix is modified in-place.
     * @note This function uses the Bareiss algorithm.
     */
    void reduced_row_echelon_bareiss() requires ExactAritmetic<T> {
        if (height == 0 || width == 0) {
            throw MatrixException::IncompatibleMatrixSize("Size 0 not permitted for row echelon form!");
        }
        T old_pivot = 1;
        const std::size_t dim = std::min(height, width);
        std::size_t pivot_column = 0;
        std::size_t swap_row;
        for (std::size_t row = 0; row < dim; row++) {
            next_column:
            if (pivot_column == width) //finished the whole matrix, no more nonzero elements
                return;
            if (operator[](row, pivot_column) == 0) {
                swap_row = row;
                for (std::size_t j = row + 1; j < height; j++) {
                    if (operator[](j, pivot_column) != 0) {
                        swap_row = j;
                        break;
                    }
                }
                if (swap_row == row) { // Matrix is singular
                    ++pivot_column;
                    goto next_column;
                }
                else {
                    swap_rows(swap_row, row);
                }
            }
            T pivot = operator[](row, pivot_column);
            for (std::size_t l = 0; l < height; l++) {
                if (l == row)
                    continue;
                T factor = operator[](l, pivot_column);
                for (std::size_t j = pivot_column; j < width; j++) {
                    T temp = pivot * operator[](l, j) - factor * operator[](row, j);
                    if (row != 0) {
                        temp /= old_pivot;
                    }
                    operator[](l, j) = temp;
                }
            }
            ++pivot_column;
            old_pivot = pivot;
        }
    }

    /**
     * @brief Calculates the determinant of the matrix.
     *
     * This function computes the determinant of the matrix. It first checks if the
     * matrix is square, as the determinant is only defined for square matrices.
     * It then creates a temporary copy of the matrix and converts it to row echelon
     * form. The determinant is then calculated based on the diagonal elements of the
     * row echelon form and the sign of the row permutations performed.
     *
     * @return The determinant of the matrix. Returns 0 if the matrix is singular.
     * @throws MatrixException::NotSquareMatrix If the matrix is not square.
     *
     * @tparam T The underlying scalar type of the matrix elements. Must satisfy either:
     * - `std::is_integral_v<T>` (integral types)
     * - `std::is_floating_point_v<T>` (floating-point types)
     * - `IsFraction<T>::value` (a type trait indicating a Fraction type).
     *
     * @requires `std::is_integral_v<T> || std::is_floating_point_v<T> || IsFraction<T>::value`
     *
     * @note This function creates a temporary copy of the matrix and does not modify the original.
     * @note For integral and floating-point types, the `row_echelon_form` function is used.
     * @note For integral types, the determinant is the last diagonal element (with sign).
     * @note For floating-point and fraction types, the determinant is the product of the
     * diagonal elements of the row echelon form, adjusted by the sign of row permutations.
     */
    [[nodiscard]] T Determinant() const requires std::is_integral_v<T> || std::is_floating_point_v<T> || IsFraction<T>::value {
        if (height != width)
            throw MatrixException::NotSquareMatrix("Determinant can only be calculated for square matrices!");
        Matrix<T> temp{*this};
        bool sign;
        bool issingular;
        if constexpr (ExactAritmetic<T>) {
            sign = temp.row_echelon_form(issingular);
        }
        else if constexpr (std::is_floating_point_v<T>) {
            sign = temp.row_echelon_form(issingular);
        }
        if (issingular) {
            return static_cast<T>(0);
        }
        if constexpr (std::is_integral_v<T>) {
            auto a = *(temp.end()-1);
            if (sign)
                return a;
            return a * -1;
        }
        T a = static_cast<T>(1);
        for (std::size_t i = 0; i < height; i++) {
            a *= temp[i,i];
        }
        if (sign)
            return a;
        return a * -1;
    }

    /**
     * @brief Calculates the rank of the matrix.
     *
     * The rank of a matrix is the dimension of the vector space spanned by its columns
     * (or rows), which is equivalent to the number of linearly independent columns (or rows).
     * This function calculates the rank by converting a temporary copy of the matrix
     * to row echelon form and counting the number of non-zero rows (which is equal to
     * the number of leading ones or pivots).
     *
     * @return The rank of the matrix.
     *
     * @tparam T The underlying scalar type of the matrix elements. Must satisfy either:
     * - `ExactAritmetic<T>` (concept for exact arithmetic types, e.g., integers, fractions)
     * - `std::is_floating_point_v<T>` (floating-point types).
     *
     * @requires `ExactAritmetic<T> || std::is_floating_point_v<T>`
     *
     * @note This function creates a temporary copy of the matrix and does not modify the original.
     * @note For exact arithmetic types, the `row_echelon_form` function is used.
     * @note The rank is determined by counting the number of non-zero diagonal elements
     * after transforming the matrix to row echelon form.
     */
    [[nodiscard]] std::size_t Rank() const requires ExactAritmetic<T> || std::is_floating_point_v<T> {
        Matrix <T> temp{*this};
        bool issingular;
        T sign = temp.row_echelon_form(issingular);
        const std::size_t dim = std::min(temp.width, temp.height);
        std::size_t i = 0;
        for (; i < dim; ++i) {
            if (temp[i, i] == 0)
                break;
        }
        return i;
    }

    //========================================
    //           Inverse operations
    //========================================

    Pair <T, Matrix<T>>
    Inverse() const requires std::is_integral_v<T> {
        return inverse_bareiss();
    }

    Matrix<T>
    Inverse() const requires std::is_floating_point_v<T> || IsFraction<T>::value {
        return inverse_fraction();
    }

    Pair <T, Matrix<T>> inverse_bareiss() const requires std::is_integral_v<T> {
        // inverse matrix and a scaling factor (denominator) is returned as the elements of the true inverse are not integers
        // outdated:
        // returns 0 if no inverse can be found, this is okay, because scaling factor (denominator) could never be 0

        if (height != width) {
            throw MatrixException::IncompatibleMatrixSize("Not square matrix has no inverse!");
            // maybe throwing is more consistent than returning this pair: return Pair<T, Matrix<T>>{0, Matrix<T>{}};
        }
        T det = Determinant();
        if (det == 0) {
            throw MatrixException::SingularMatrix("Singular matrix has no inverse!");
        }
        Matrix <T> newmatr = Augment_with_identity();
        newmatr.reduced_row_echelon_bareiss();
        T scale = newmatr[height - 1, width - 1];
        /*for (std::size_t i = 0; i < height; i++) {
            T row_scale = newmatr[i, i] / scale; //row scale can be 0? - only if singular, so no problem
            if (row_scale != 0) {
                for (std::size_t j = 0; j < height; j++) {
                    newmatr[i, j + height] = newmatr[i, j + height] / row_scale;
                }
            }
        }*/
        auto vv = newmatr.Split_augmented();
        Pair <T, Matrix<T>> result{scale, vv.second()};
        return result;
    }

    Matrix<T> inverse_fraction() const requires IsFraction<T>::value || std::is_floating_point_v<T> {
        if (height == 0 || width == 0) {
            throw MatrixException::IncompatibleMatrixSize("");
        }
        if (height != width) {
            throw MatrixException::NotSquareMatrix("");
        }
        Matrix <T> augmented = Augment_with_identity();
        for (size_t i = 0; i < height; ++i) {
            // Find pivot row
            size_t pivot_row = i;
            while (pivot_row < height && augmented[pivot_row, i] == static_cast<T>(0)) {
                pivot_row++;
            }
            if (pivot_row == height) {
                // No non-zero pivot found, matrix is singular
                throw MatrixException::SingularMatrix("");
            }
            if (pivot_row != i) {
                augmented.swap_rows(i, pivot_row);
            }

            // Normalize the current row
            T pivot_value = augmented[i, i];
            T reciprocal;
            if constexpr (std::is_floating_point_v<T>) {
                reciprocal = 1/pivot_value;
            }
            else if constexpr (IsFraction<T>::value) {
                reciprocal = pivot_value.multiplicative_inverse();
            }
            augmented.multiply_row_by_number(i, reciprocal);

            // Eliminate other rows
            /*for (size_t k = 0; k < height; ++k) {
                if (k != i) {
                    T factor = augmented[k, i];
                    for (size_t j = i; j < augmented.width; ++j) {
                        augmented[k, j] = augmented[k, j] - factor * augmented[i, j];
                    }
                }
            }*/
            for (size_t k = 0; k < height; ++k) {
                if (k != i) {
                    const T factor = augmented[k, i];

                    std::transform(
                            augmented.begin(k), augmented.begin(k) + augmented.width,  // Input range
                            augmented.begin(i),  // Second input range
                            augmented.begin(k),  // Output range
                            [factor](T a, T b) { return a - factor * b; }  // Transformation
                    );
                }
            }
        }
        return augmented.Split_augmented().second();
    }

    //========================================
    //        Linear solver operations
    //========================================

    T linear_solver(Matrix <T> &b) const requires std::is_integral_v<T> || std::is_floating_point_v<T> ||
                                                  IsFraction<T>::value {
        if constexpr (std::is_integral_v<T>) {
            return linear_solver_bareiss(b);
        }
        else {
            return linear_solver_gauss(b);
        }
    }

    T linear_solver_bareiss(Matrix <T> &b) const requires ExactAritmetic<T> {
        // b in place modified, scale is returned
        // 'this' represents the matrix A in Ax = b
        // b represents the vector b in Ax = b
        if (height == 0 || width == 0) {
            throw MatrixException::IncompatibleMatrixSize("");
        }
        if (b.height != height || b.width != 1) {
            throw MatrixException::IncompatibleMatrixSize("RHS cannot be wider than 1!");
        }
        if (height != width) {
            throw MatrixException::NotSquareMatrix("");
        }
        Matrix <T> augmented = Augment_with_matrix(b);
        augmented.reduced_row_echelon_bareiss();
        T scale = augmented[height - 1, width - 1];
        if (scale == 0) { //solution not unique or no solution
            return 0;
        }
        for (std::size_t i = 0; i < b.height; ++i) {
            b[i, 0] = augmented[i, width];
        }
        return scale;
    }

    T linear_solver_gauss(Matrix<T>& b) const requires IsFraction<T>::value || std::is_floating_point_v<T> {
        // b in place modified, 1 is returned
        // the return of 1 is becuase the integer version has to return the denominator.
        // It is nicer if the integer and fraction/float version has the same function signature.
        if (height == 0 || width == 0) {
            throw MatrixException::IncompatibleMatrixSize("");
        }
        if (b.height != height || b.width != 1) {
            throw MatrixException::IncompatibleMatrixSize("RHS cannot be wider than 1!");
        }
        if (height != width) {
            throw MatrixException::NotSquareMatrix("");
        }
        Matrix <T> augmented = Augment_with_matrix(b);
        augmented.reduced_row_echelon_gaussian(); //exceptions here?
        T scale = augmented[height - 1, width - 1];
        if (scale == 0) //solution not unique or no solution
            return 0;
        for (std::size_t i = 0; i < b.height; ++i) {
            b[i, 0] = augmented[i, width] / augmented[i,i];
            // the solution has to be scaled, because reduced_row_echelon is not actually a completely reduced form,
            // rather the pivots can be anything (not necessarily 1)
        }
        return static_cast<T>(1);
    }
};

/**
 * @brief Overloads the output stream operator for printing a matrix.
 *
 * @tparam T The type of elements stored in the matrix.
 * @param ostream The output stream.
 * @param matrix The matrix to print.
 * @return The output stream.
 */
template<Printable T>
std::ostream& operator<<(std::ostream& ostream, const Matrix<T>& matrix) {
    auto width = matrix.Width();
    auto height = matrix.Height();
    for (std::size_t i = 0; i < height; ++i) {
        for (std::size_t j = 0; j < width; ++j) {
            ostream << matrix[i, j] << ' ';
        }
        ostream << '\n';
    }
    return ostream;
}
#endif //QVMLBR_MATRIX_H
