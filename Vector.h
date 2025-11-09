/**
 * @file Vector.h
 * @brief Implements a Vector template class, intended to conform to STL standards.
 */

#ifndef QVMLBR_VECTOR_H
#define QVMLBR_VECTOR_H

#include <initializer_list>
#include <cstring>
#include <memory>
#include <sstream>
#include <utility>
#include <algorithm>
#include <execution>
#include <cstddef>
#include "Exceptions.h"
#include "Concepts.h"


/**
 * @brief A dynamic array implementation.
 * @tparam T The type of elements stored in the vector.
 */
template <typename T> class Vector {
private:
    std::size_t size; ///< The number of elements currently in the vector.
    std::size_t _capacity; ///< The total allocated memory capacity.
    std::unique_ptr<T[]> buffer; ///< The buffer holding the vector's elements.

    /**
     * @brief Doubles the capacity of the vector.
     * @details Allocates a new buffer with double the capacity, copies the existing elements, and updates the buffer.
     */
    void grow() noexcept {
        if (_capacity == 0)
            _capacity = 4;
        else
            _capacity *= 2;
        std::unique_ptr<T[]> new_buffer = std::make_unique<T[]>(_capacity);
        std::copy(buffer.get(), buffer.get()+size, new_buffer.get());
        buffer = std::move(new_buffer);
    }

public:
    /**
     * @brief Iterator type for the vector.
     */
    using iterator = T*;
    /**
     * @brief Const iterator type for the vector.
     */
    using const_iterator = const T*;

    /**
     * @brief Returns the template parameter type of the Vector.
     *
     * @return The type T.
     */
    using value_type = T;

    /**
     * @brief Default constructor.
     * @details Initializes an empty vector with no allocated memory.
     */
    explicit Vector() {
        buffer = nullptr;
        size = 0;
        _capacity = 0;
    }

    /**
     * @brief Constructor from an initializer list.
     * @param l The initializer list.
     */
    Vector(std::initializer_list<T> l) {
        size = l.size();
        _capacity = size;
        buffer = std::make_unique<T[]>(_capacity);
        int i = 0;
        for (auto it = l.begin(); it != l.end(); ++it) [[likely]] {
            buffer[i++] = *it;
        }
    }

    /**
     * @brief Constructor with initialization to value.
     * @param desired_length The length of the vector.
     * @param desired_value The value each element of the vector should be initialized as.
     */
    Vector(const std::size_t desired_length, const T& desired_value) : size(desired_length), _capacity(desired_length), buffer(new T[desired_length]) {
        std::for_each(std::execution::par_unseq, begin(), end(), [&](auto& x) { x = desired_value; });
        /*auto it = begin();
        auto ed = end();
        for (;it != ed; ++it){
            *it = desired_value;
        }*/
    }

    /**
     * @brief Default destructor.
     */
    ~Vector() = default;

    /**
     * @brief Copy constructor.
     * @param other The vector to copy from.
     */
    Vector(const Vector<T>& other) {
        buffer.reset(new T[other._capacity]);
        _capacity = other._capacity;
        size = other.size;
        std::copy(other.buffer.get(), other.buffer.get() + size, buffer.get()); //copy instead of memcpy
        //bad because unique is ref and not pointer: std::copy(other.buffer[0], other.buffer[0]+size, buffer[0]);
    }

    /**
     * @brief Move constructor.
     * @param other The vector to move from.
     */
    Vector(Vector<T>&& other) noexcept : Vector<T>() {
        swap(*this, other);
    }

    /* Copy assignment operator: this would be nicer, but error: ambiguous overload for ‘operator=’ (operand types are ‘Vector<int>’ and ‘std::remove_reference<Vector<int>&>::type’ {aka ‘Vector<int>’}) vec2 = std::move(vec1); // Move assignment
     * Vector<T>& operator=(Vector<T> other) { //copy assignment based on copy and swap (https://stackoverflow.com/questions/3279543/what-is-the-copy-and-swap-idiom)
        swap(*this, other);
        return *this;
    }*/


    /**
     * @brief Copy assignment operator.
     * @param other The vector to copy from.
     * @return A reference to the assigned vector.
     */
    Vector<T>& operator=(const Vector<T>& other) {
        Vector<T> temp(other);
        swap(*this, temp);
        return *this;
    }

    /**
     * @brief Move assignment operator.
     * @param other The vector to move from.
     * @return A reference to the assigned vector.
     */
    Vector<T>& operator=(Vector<T>&& other) noexcept {
        if(this != &other) [[likely]] {
            size = other.size;
            _capacity = other._capacity;
            buffer = std::move(other.buffer);
        }
        return *this;
    }

    /**
     * @brief Swaps the contents of two vectors.
     * @param one The first vector.
     * @param other The second vector.
     */
    friend void swap(Vector<T>& one, Vector<T>& other) noexcept { //why public friend member function: https://stackoverflow.com/questions/5695548/public-friend-swap-member-function
        using std::swap;
        swap(one.size, other.size);
        swap(one._capacity, other._capacity);
        swap(one.buffer, other.buffer);
    }

    /**
     * @brief Dot product operator.
     * @param other The vector to calculate the dot product with.
     * @return The dot product.
     * @throws std::invalid_argument If the vectors have different sizes.
     */
    T operator*(Vector<T>& other) const requires Product_available<T> { //dot product operator //https://stackoverflow.com/questions/51432459/enable-member-functions-of-class-templates-using-concepts //https://stackoverflow.com/questions/54275019/concept-based-template-member-functions-overloads
        if (size != other.size)
            throw std::invalid_argument("Dot product only between vectors of equal length!");
        T result{}; //value initialized, should be 0
        for (std::size_t i = 0; i < size; ++i) [[likely]] {
            result += buffer[i]*other.buffer[i];
        }
        return result;
    }

    /**
     * @brief Access element at index.
     * @param index The index of the element.
     * @return A reference to the element.
     */
    T& operator[](std::size_t index) noexcept {
        return buffer[index];
    }

    /**
     * @brief Access element at index (const version).
     * @param index The index of the element.
     * @return A const reference to the element.
     */
    const T& operator[](std::size_t index) const noexcept {
        return buffer[index];
    }

    /**
     * @brief Get a reference to the first element.
     * @return A reference to the first element.
     */
    [[nodiscard]] T& front() { return buffer[0]; }
    [[nodiscard]] const T& front() const { return buffer[0]; }

    /**
     * @brief Get a reference to the last element.
     * @return A reference to the last element.
     */
    [[nodiscard]] T& back() {
        if (size == 0)
            throw VectorExceptions::VectorEmpty("");
        return buffer[size-1];
    }
    [[nodiscard]] const T& back() const {
        if (size == 0)
            throw VectorExceptions::VectorEmpty("");
        return buffer[size-1];
    }

    /**
     * @brief Access element at index with bounds checking.
     * @param index The index of the element.
     * @return A const reference to the element.
     * @throws std::out_of_range If the index is out of bounds.
     */
    [[nodiscard]] const T& at(std::size_t index) const {
        if (size <= index)
            throw std::out_of_range("Vector index too large!");
        return buffer[index];
    }

    /**
     * @brief Get the capacity of the vector.
     * @return The capacity.
     */
    [[nodiscard]] std::size_t capacity() const {
        return _capacity;
    }


    /**
     * @brief Ensures vector has at least new_capacity capacity. Can be more.
     * @param new_capacity The desired new minimum capacity.
     */
    void reserve(std::size_t new_capacity) noexcept {
        if (new_capacity > _capacity) {
            _capacity = new_capacity;
            std::unique_ptr<T[]> new_buffer = std::make_unique<T[]>(_capacity);
            if (buffer.get())
                std::copy(buffer.get(), buffer.get()+size, new_buffer.get());
            buffer = std::move(new_buffer);
        }
    }

    /**
     * @brief Get the number of elements in the vector.
     * @return The size.
     */
    [[nodiscard]] std::size_t len() const {
        return size;
    }

    /**
     * @brief Appends an element to the end of the vector.
     * @param item The element to append.
     */
    /*void push_back(T item) {
        if (_capacity == size)
            grow();
        buffer[size++] = item;
    }*/

    void push_back(T&& item) {
        if (_capacity == size)
            grow();
        buffer[size++] = std::move(item);
    }
    void push_back(const T& item) {
        if (_capacity == size)
            grow();
        buffer[size++] = item;
    }

    /**
     * @brief Removes and returns the last element.
     * @return The last element.
     * @throws std::out_of_range If the vector is empty.
     */
    T pop_back() {
        if(size == 0)
            throw std::out_of_range("Cannot pop from empty vector!");
        return buffer[--size];
    }

    /**
 * @brief Removes and returns the first element, resizing the vector.
 * @return The first element.
 * @throws std::out_of_range If the vector is empty.
 */
    T pop_front() {
        if(size == 0)
            throw std::out_of_range("Cannot pop from empty vector!");
        const auto temporary_size = size - 1;
        auto temp_buffer = std::make_unique<T[]>(temporary_size);
        auto it = begin()+1;
        T first = *begin();
        std::copy(it, end(), temp_buffer.get());
        buffer.reset(temp_buffer.release());
        return first;
    }

    /**
     * @brief Inserts an item at a specified index in the vector.
     *
     * This function inserts a copy of the provided `item` into the vector
     * at the given `index`. If the `index` is out of the current bounds
     * of the vector (i.e., greater than or equal to the current size),
     * a `VectorExceptions::VectorIndexOutOfRange` exception is thrown.
     * If the vector's capacity is reached before insertion, the vector's
     * internal buffer will be automatically resized to accommodate the new element.
     * Elements at and after the insertion `index` are shifted one position to the right.
     *
     * @param index The index at which the `item` should be inserted.
     * Must be less than the current size of the vector.
     * @param item  The item to be inserted into the vector. A copy of this
     * item will be stored.
     *
     * @throws VectorExceptions::VectorIndexOutOfRange If `index` is not within
     * the valid range [0, size()).
     */
    void insert(const std::size_t index, const T& item) {
        if (index >= size)
            throw VectorExceptions::VectorIndexOutOfRange(index, size);
        if (size == _capacity)
            grow();
        std::copy_backward(buffer.get()+index, buffer.get()+size, buffer.get()+size+1);
        buffer[index] = item;
        size++;
    }

    /**
     * @brief Constructs and inserts a new element at the specified index in the vector.
     *
     * This function constructs a new element in-place at the given `index` using
     * the provided arguments. If the `index` is out of the current bounds of the
     * vector (i.e., greater than or equal to the current size), a
     * `VectorExceptions::VectorIndexOutOfRange` exception is thrown. If the vector's
     * capacity is reached before insertion, the vector's internal buffer will be
     * automatically resized to accommodate the new element. Elements at and after
     * the insertion `index` are shifted one position to the right.
     *
     * @tparam Args The types of the arguments passed to the constructor of `T`.
     * @param index The index at which the new element should be inserted.
     * Must be less than the current size of the vector.
     * @param args Arguments to forward to the constructor of the element type `T`.
     *
     * @throws VectorExceptions::VectorIndexOutOfRange If `index` is not within
     * the valid range [0, size()).
     *
     * @note This function requires that the element type `T` is MoveConstructible.
     */
    template <typename... Args>
    void emplace(const std::size_t index, Args&&... args) {
        if (index > size)
            throw VectorExceptions::VectorIndexOutOfRange(index, size);
        if (size == _capacity)
            grow();
        std::move_backward(buffer.get() + index, buffer.get() + size, buffer.get() + size + 1);
        new (buffer.get() + index) T(std::forward<Args>(args)...);
        size++;
    }

    /**
     * @brief Transfers ownership of the buffer.
     * @param v_size The size of the vector after the transfer.
     * @return A pointer to the buffer.
     */
    T* rob(size_t& v_size) {
        if(buffer == nullptr){
            v_size = 0;
            return nullptr;
        }
        v_size = size;
        _capacity = size = 0;
        return buffer.release();
    }

    /**
     * @brief Returns an iterator to the beginning of the vector.
     * @return An iterator to the beginning.
     */
    iterator begin() {
        return buffer.get();
    }

    /**
     * @brief Returns a const iterator to the beginning of the vector.
     * @return A const iterator to the beginning.
     */
    [[nodiscard]] const_iterator begin() const {
        return buffer.get();
    }

    /**
     * @brief Returns an iterator to the end of the vector.
     * @return An iterator to the end.
     */
    iterator end() {
        return buffer.get() + size;
    }

    /**
     * @brief Returns a const iterator to the end of the vector.
     * @return A const iterator to the end.
     */
    [[nodiscard]] const_iterator end() const {
        return buffer.get() + size;
    }

    /**
     * @brief Checks if two vectors are equal.
     * @param other The vector to compare with.
     * @return True if the vectors are equal, false otherwise.
     */
    bool operator==(const Vector<T>& other) const {
        // maybe something like
        // return size == other.size && std::ranges::equal(*this, other);
        if (size != other.size) {
            return false;
        }
        auto ot = other.begin();
        for (auto it = begin(); it != end(); ++it, ++ot) {
            if (*it != *ot) {
                return false;
            }
        }
        return true;
    }

    /**
     * @brief Compares two vectors using the spaceship operator.
     * @param other The vector to compare with.
     * @return A strong_ordering indicating the relative order of the vectors.
     */
    std::strong_ordering operator<=>(const Vector<T>& other) const {
        if (size != other.size) {
            return size <=> other.size; // Different sizes, compare based on size
        }
        auto ot = other.begin();
        for (auto it = begin(); it != end(); ++it, ++ot) {
            if (*it != *ot) {
                return *it <=> *ot;
            }
        }
        /* without iterators:
         * for (std::size_t i = 0; i < size; ++i) {
            if (buffer[i] != other.buffer[i]) {
                return buffer[i] <=> other.buffer[i]; // Compare elements if different
            }
        }*/
        return std::strong_ordering::equal; // All elements are equal
    }

    /**
     * @brief Reduces the capacity of the vector to match its size.
     * @details If the capacity is greater than the size, a new buffer is allocated with the size as its capacity,
     * the elements are copied, and the buffer is updated.
     */
    void shrink_to_fit() {
        if (size < _capacity) [[likely]] {
            _capacity = size;
            std::unique_ptr<T[]> new_buffer = std::make_unique<T[]>(_capacity);
            std::copy(buffer.get(), buffer.get() + size, new_buffer.get());
            buffer = std::move(new_buffer);
        }
    }

    [[nodiscard]] bool empty() const{
        return size == 0;
    }

    void clear() {
        size = 0;
        _capacity = 0;
        buffer.reset();
    }
};

template <Printable T>
std::ostream& operator<<(std::ostream& os, const Vector<T>& vec) {
    os << "<";
    if (!vec.empty()) {
        os << vec[0];
        auto ed = vec.end();
        for (auto it = vec.begin()+1;it != ed; ++it) {
            os << ", " << *it;
        }
    }
    os << ">"; // End with a closing bracket
    return os;
}

/*template <Printable T> std::ostream& operator<<(std::ostream& os, Vector<T> vec){
    std::for_each(vec.begin(), vec.end(), [&](const T& element){os << element; });
    return os;
}*/

/* this also works
template <Printable T>
std::ostream &operator<<(std::ostream &os, const Vector<T> &v) {
    for (const auto &e : v) os << e;
    return os;
}
*/


template <std::size_t DimensionCount> class CounterVector {
private:
    Vector<std::size_t> internalvector;
public:
    CounterVector () : internalvector() {
        for (std::size_t i = 0; i < DimensionCount; ++i) {
            internalvector.push_back(0);
        }
        internalvector.shrink_to_fit();
    }

    explicit CounterVector (Vector<std::size_t> input_vector) : internalvector(std::move(input_vector)) {
        internalvector.shrink_to_fit();
    }
};

//template deduction guide - not working
/*template<std::size_t size>
CounterVector(Vector<std::size_t> initvector) -> CounterVector<initvector.len()>;*/

/* aim:
 * CounterVector abc {Vector{1,2,3}} instead of CounterVector<3> abc {Vector{1,2,3}}
 *
 *
 * [0,0,2]
 * [0,1,0]
 * [0,1,1]
 * [0,1,2]
 * [0,2,0]
 * [0,2,1]
 * [0,2,2]
 * [0,3,0]
 * [0,3,1]
 * [0,3,2]
 * [1,0,0]
 * [1,0,1]
 *
 *
*/
#endif //QVMLBR_VECTOR_H