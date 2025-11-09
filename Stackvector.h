/**
 * @file Stackvector.h
 * @brief Defines the Stackvector class, a hybrid stack/heap data structure.
 */

#ifndef STACKVECTOR_H
#define STACKVECTOR_H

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
#include <iostream>
#include <iterator>
#include <compare>
#include <stdexcept>
#include <array>

/**
 * @brief Iterator class for Stackvector.
 *
 * Provides iterator functionality for traversing the elements within a Stackvector.  This iterator
 * supports random access.
 *
 * @tparam T The type of element stored in the Stackvector.
 */
template<typename T>
class StackVectorIterator {
private:
    T* first_start;  ///< Pointer to the beginning of the first (stack) chunk.
    T* first_end;    ///< Pointer to the end of the first (stack) chunk.
    T* second_start; ///< Pointer to the beginning of the second (heap) chunk, if it exists.
    T* second_end;   ///< Pointer to the end of the second (heap) chunk, if it exists.
    T* current;      ///< Pointer to the current element being pointed to by the iterator.

    /**
     * @brief Calculates the offset of the current iterator position from the beginning of the Stackvector.
     * @return The offset as a signed difference.
     * @throws IteratorExceptions::IteratorOutOfRange if the iterator is out of bounds.
     */
    [[nodiscard]] ptrdiff_t offset() const {
        ptrdiff_t first_chunk_size = first_end - first_start;
        if (current >= first_start && current < first_end) {
            return current - first_start;
        } else if (second_start != nullptr && current >= second_start && current < second_end) {
            return first_chunk_size + (current - second_start);
        } else if (current == first_end && second_start == nullptr) {
            return first_chunk_size;
        } else if (current == second_end) {
            return first_chunk_size + (second_end - second_start);
        }
        else {
            throw IteratorExceptions::IteratorOutOfRange("Iterator out of bounds");
        }
    }

    /**
     * @brief Returns a pointer to the element at a given offset.
     * @param n The offset from the beginning of the Stackvector.
     * @return A pointer to the element at the specified offset, or nullptr if the offset is invalid.
     * @throws IteratorExceptions::IteratorOutOfRange if n is negative.
     */
    T* element_at_offset(const ptrdiff_t n) const {
        if (n<0)
            throw IteratorExceptions::IteratorOutOfRange("Element at n undefined if n is negative!");
        ptrdiff_t first_size = first_end - first_start;
        if (n >= 0 && n < first_size) {
            return first_start + n;
        } else if (n == first_size && second_start == nullptr) {
            return first_end;
        } else if (n >= first_size && n <= first_size + (second_end - second_start)) {
            return second_start + (n - first_size);
        } else {
            return nullptr;
        }
    }

public:
    using iterator_category = std::random_access_iterator_tag; ///< The category of the iterator (random access).
    using value_type = T;                                      ///< The type of the value being iterated over.
    using reference = T&;                                        ///< The type of reference to the value.
    using pointer = T*;                                          ///< The type of pointer to the value.
    using difference_type = std::ptrdiff_t;                     ///< The type representing the difference between two iterators.

    /**
     * @brief Constructor for StackVectorIterator.
     * @param first_start_ptr Pointer to the start of the first chunk.
     * @param first_end_ptr Pointer to the end of the first chunk.
     * @param second_start_ptr Pointer to the start of the second chunk.
     * @param second_end_ptr Pointer to the end of the second chunk.
     * @param current_ptr Pointer to the initial position of the iterator.
     * @throws IteratorExceptions::IteratorOutOfRange if the provided bounds are invalid.
     */
    StackVectorIterator(T* first_start_ptr, T* first_end_ptr, T* second_start_ptr, T* second_end_ptr, T* current_ptr)
        : first_start(first_start_ptr), first_end(first_end_ptr),
          second_start(second_start_ptr), second_end(second_end_ptr),
          current(current_ptr) {
        if (first_end < first_start) {
            throw IteratorExceptions::IteratorOutOfRange("Invalid Iterator bounds");
        }
        if (second_start != nullptr && second_end < second_start) {
            throw IteratorExceptions::IteratorOutOfRange("Invalid Iterator bounds");
        }
    }

    /**
     * @brief Dereferences the iterator to access the element it points to.
     * @return A reference to the element.
     * @throws IteratorExceptions::IteratorOutOfRange if the iterator is out of bounds.
     */
    reference operator*() const {
        if (first_start<= current && current < first_end || (second_start != nullptr && second_start <= current && current < second_end)) {
            return *current;
        }
        throw IteratorExceptions::IteratorOutOfRange("Iterator out of bounds, cannot be dereferenced!");
    }

    /**
     * @brief Returns a pointer to the element the iterator points to.
     * @return A pointer to the element.
     */
    pointer operator->() const { return current; }

    /**
     * @brief Pre-increment operator.  Moves the iterator to the next element.
     * @return A reference to the iterator after incrementing.
     */
    StackVectorIterator& operator++() {
        // Check if current is pointing to the last valid element of the first chunk
        if (current == first_end - 1) {
            // If there's a second chunk, move to its start. Otherwise, move to the end position of the first chunk.
            current = (second_start != nullptr) ? second_start : first_end;
        }
        // Check if current is pointing to the last valid element of the second chunk
        else if (current == second_end - 1) { // Note: second_end is only non-null if second_start is non-null
            current = second_end; // Move to the end position of the second chunk
        }
        // Check if current is already at the end state (prevent further increment)
        else if (current == first_end && second_start == nullptr) {
            // At end (single chunk), do nothing.
        } else if (current == second_end) {
            // At end (two chunks), do nothing.
        }
        // Otherwise, just increment normally within the current chunk
        else {
            ++current;
        }
        return *this;
    }

    /**
     * @brief Post-increment operator.  Moves the iterator to the next element.
     * @return A copy of the iterator before incrementing.
     */
    StackVectorIterator operator++(int) {
        StackVectorIterator temp = *this;
        ++(*this);
        return temp;
    }

    /**
     * @brief Pre-decrement operator.  Moves the iterator to the previous element.
     * @return A reference to the iterator after decrementing.
     */
    StackVectorIterator& operator--() {
        if (current == second_start && first_end != first_start)
            current = first_end - 1;
        else if (current == second_start && first_end == first_start)
            current = first_start;
        else if (current == first_start) { } // Stay at the beginning
        else if (current > second_start && current <= second_end ||
                 current > first_start && current <= first_end)
            --current;
        return *this;
    }

    /**
     * @brief Post-decrement operator.  Moves the iterator to the previous element.
     * @return A copy of the iterator before decrementing.
     */
    StackVectorIterator operator--(int) {
        StackVectorIterator temp = *this;
        --(*this);
        return temp;
    }

    /**
     * @brief Adds a signed offset to the iterator.
     * @param n The offset to add.
     * @return A reference to the iterator after adding the offset.
     * @throws IteratorExceptions::IteratorOutOfRange if the resulting position is out of bounds.
     */
    StackVectorIterator& operator+=(const difference_type n) {
        T* new_current = element_at_offset(offset() + n);
        if (new_current) {
            current = new_current;
        } else {
            throw IteratorExceptions::IteratorOutOfRange("Iterator out of bounds");
        }
        return *this;
    }

    /**
     * @brief Returns a new iterator that is offset from the current iterator by n.
     * @param n The offset.
     * @return A new StackVectorIterator with the calculated offset.
     */
    StackVectorIterator operator+(const difference_type n) const {
        StackVectorIterator temp = *this;
        temp += n;
        return temp;
    }

    /**
     * @brief Subtracts a signed offset from the iterator.
     * @param n The offset to subtract.
     * @return A reference to the iterator after subtracting the offset.
     */
    StackVectorIterator& operator-=(const difference_type n) {
        return (*this) += -n;
    }

    /**
     * @brief Returns a new iterator that is offset from the current iterator by -n.
     * @param n The offset.
     * @return A new StackVectorIterator with the calculated offset.
     */
    StackVectorIterator operator-(const difference_type n) const {
        StackVectorIterator temp = *this;
        temp -= n;
        return temp;
    }

    /**
     * @brief Accesses the element at a given offset from the current iterator position.
     * @param n The offset.
     * @return A reference to the element at the offset.
     */
    reference operator[](const difference_type n) const {
        return *(operator+(n));
    }

    /**
     * @brief Compares two iterators for ordering.
     * @param lhs The left-hand side iterator.
     * @param rhs The right-hand side iterator.
     * @return The result of the comparison.
     * @throws IteratorExceptions::IteratorOutOfRange if the iterators belong to different containers.
     */
    friend std::strong_ordering operator<=>(const StackVectorIterator& lhs, const StackVectorIterator& rhs) {
        if (lhs.first_start != rhs.first_start || lhs.first_end != rhs.first_end ||
            lhs.second_start != rhs.second_start || lhs.second_end != rhs.second_end) {
                throw IteratorExceptions::IteratorOutOfRange("Comparing iterators of different containers is undefined behaviour!");
            }
        return lhs.offset() <=> rhs.offset();
    }

    /**
      * @brief Equality operator for two iterators.
      * @param lhs The left hand side iterator.
      * @param rhs The right hand side iterator.
      * @return true if the two iterators are equal, false otherwise.
      */
    friend bool operator==(const StackVectorIterator& lhs, const StackVectorIterator& rhs) {
        if (lhs.current == rhs.current) {
            return true;
        }
        return (lhs <=> rhs) == std::strong_ordering::equal;
    }

    /**
     * @brief Calculates the difference between two iterators.
     * @param lhs The left-hand side iterator.
     * @param rhs The right-hand side iterator.
     * @return The difference between the two iterators.
     */
    friend difference_type operator-(const StackVectorIterator& lhs, const StackVectorIterator& rhs) {
        return lhs.offset() - rhs.offset();
    }
};

/**
 * @brief A hybrid stack/heap vector class.
 *
 * Stackvector is a container that stores elements in a fixed-size stack buffer
 * for small sizes and dynamically allocates memory on the heap for larger sizes.
 * This provides efficient storage for both small and large numbers of elements.
 *
 * @tparam T The type of element to store in the Stackvector.
 * @tparam stack_buffer_size The size of the stack buffer.  Defaults to 16.
 */
template <typename T, std::size_t stack_buffer_size = 16>
class Stackvector {
private:
    std::size_t size;                       ///< The current number of elements in the Stackvector.
    std::size_t _capacity;                    ///< The total number of elements the Stackvector can hold
                                           ///<  without reallocating.
    std::unique_ptr<T[]> buffer;          ///< A pointer to the dynamically allocated buffer on the heap, if used.
    std::array<T, stack_buffer_size> stackbuffer; ///< The fixed-size stack buffer.

    /**
     * @brief Resizes the Stackvector's buffer, potentially moving data from the stack to the heap
     * or reallocating the heap.
     * @param how_much The amount by which to increase the capacity. If 0, the capacity is doubled
     * (or increased to stack_buffer_size if currently using only the stack).
     * @note This function may throw exceptions if memory allocation fails.
     */
    void grow(std::size_t how_much = 0) noexcept {
        if (_capacity == stack_buffer_size) {
            buffer.reset(); // ensure any existing buffer is released.
            if (how_much == 0) {
                buffer = std::make_unique<T[]>(stack_buffer_size);
                _capacity = stack_buffer_size*2;
            }
            else {
                buffer = std::make_unique<T[]>(how_much);
                _capacity = stack_buffer_size + how_much;
            }
        }
        else {
            std::size_t heap_capacity = _capacity-stack_buffer_size;
            if (how_much == 0) {
                std::unique_ptr<T[]> new_buffer = std::make_unique<T[]>(heap_capacity*2);
                _capacity = stack_buffer_size+2*heap_capacity;
                std::copy(buffer.get(), buffer.get()+size-stack_buffer_size, new_buffer.get());
                buffer = std::move(new_buffer);
            }
            else {
                std::unique_ptr<T[]> new_buffer = std::make_unique<T[]>(heap_capacity+how_much);
                _capacity = stack_buffer_size+heap_capacity+how_much;
                std::copy(buffer.get(), buffer.get()+size-stack_buffer_size, new_buffer.get());
                buffer = std::move(new_buffer);
            }
        }
    }

public:
    using value_type = T; ///< The type of the elements stored in the Stackvector.

    /**
     * @brief Default constructor.  Initializes an empty Stackvector.
     */
    explicit Stackvector() : size(0), _capacity(stack_buffer_size), buffer(), stackbuffer() { }

    /**
     * @brief Constructor that initializes the Stackvector with the elements from the given initializer list.
     * @param l The initializer list.
     */
    Stackvector(std::initializer_list<T> l) : size(l.size()), _capacity(stack_buffer_size), buffer(), stackbuffer() {
        if (size > stack_buffer_size) {
            buffer = std::make_unique<T[]>(size-stack_buffer_size);
            _capacity += size-stack_buffer_size;
            if(_capacity != l.size())
                std::abort();
        }
        std::size_t i = 0;
        for (auto element : l) {
            if (i<stack_buffer_size) {
                stackbuffer[i] = element;
            }
            else {
                buffer[i-stack_buffer_size] = element;
            }
            i++;
        }
    }

     /**
     * @brief Constructor that initializes the Stackvector with a specific number of elements
     * all set to a desired value.
     * @param desired_length The number of elements in the Stackvector.
     * @param desired_value The value to which all elements are initialized.
     */
    Stackvector(const std::size_t desired_length, const T& desired_value) : size(desired_length), _capacity(stack_buffer_size), buffer(), stackbuffer() {
        if (desired_length > stack_buffer_size) {
            grow(desired_length-stack_buffer_size);
            if(_capacity != desired_length)
                std::abort();
        }
        std::for_each(std::execution::par_unseq, begin(), end(), [&](auto& x) { x = desired_value; });
    }

    /**
     * @brief Destructor.  Handles deallocation of the heap buffer, if it exists.
     */
    ~Stackvector() = default;

    /**
     * @brief Copy constructor.  Creates a new Stackvector as a copy of another Stackvector.
     * @param other The Stackvector to copy.
     */
    Stackvector(const Stackvector& other) : size(other.size), _capacity(other._capacity), buffer(), stackbuffer() {
        if (other.size > stack_buffer_size) {
            buffer.reset(new T[other._capacity-stack_buffer_size]);
        }
        std::copy(std::execution::par_unseq, other.begin(), other.end(), begin());
    }

    /**
     * @brief Move constructor.  Creates a new Stackvector by moving the resources from another Stackvector.
     * @param other The Stackvector to move from.  other is left in a valid, but unspecified state.
     */
    Stackvector(Stackvector&& other) noexcept : Stackvector() {
        swap(*this, other);
    }

    /**
     * @brief Copy assignment operator.  Assigns the contents of another Stackvector to this Stackvector.
     * @param other The Stackvector to copy from.
     * @return A reference to this Stackvector.
     */
    Stackvector& operator=(const Stackvector& other) {
        Stackvector temp(other);
        swap(*this, temp);
        return *this;
    }

    /**
     * @brief Move assignment operator.  Assigns the contents of another Stackvector to this Stackvector
     * by moving the resources.
     * @param other The Stackvector to move from. other is left in a valid, but unspecified state.
     * @return A reference to this Stackvector.
     */
    Stackvector& operator=(Stackvector&& other) noexcept {
        if(this != &other) [[likely]] {
            size = other.size;
            _capacity = other._capacity;
            buffer = std::move(other.buffer);
            stackbuffer = std::move(other.stackbuffer);
        }
        return *this;
    }

     /**
     * @brief Swaps the contents of two Stackvectors.
     * @param one The first Stackvector.
     * @param other The second Stackvector.
     */
    friend void swap(Stackvector<T>& one, Stackvector<T>& other) noexcept {
        using std::swap;
        swap(one.size, other.size);
        swap(one._capacity, other._capacity);
        swap(one.buffer, other.buffer);
        swap(one.stackbuffer, other.stackbuffer);
    }

    /**
     * @brief Calculates the dot product of this Stackvector with another Stackvector.
     * @param other The other Stackvector.
     * @return The dot product of the two vectors.
     * @throws VectorExceptions::IncompatibleVectorSizes if the vectors have different sizes.
     *
     * Requires that the element type T supports the product operation.
     */
    T operator*(Stackvector& other) const requires Product_available<T> {
        if (size != other.size)
            throw VectorExceptions::IncompatibleVectorSizes("Dot product only between vectors of equal length!");
        T result{};
        auto newres = std::inner_product(
            buffer.begin(), buffer.end(),
            other.buffer.begin(),
            result
        );
        return newres;
    }

    /**
     * @brief Accesses an element at a specified index using the array access operator.
     * Provides non-const access.
     * @param index The index of the element to access.
     * @return A reference to the element at the specified index.
     *
     * No bounds checking is performed.  For checked access, use the at() method.
     */
    T& operator[](std::size_t index) noexcept {
        if (index >= stack_buffer_size)
            return buffer[index-stack_buffer_size];
        return stackbuffer[index];
    }

    /**
     * @brief Accesses an element at a specified index using the array access operator.
     * Provides const access.
     * @param index The index of the element to access.
     * @return A const reference to the element at the specified index.
     *
     * No bounds checking is performed.  For checked access, use the at() method.
     */
    const T& operator[](std::size_t index) const noexcept {
        if (index >= stack_buffer_size)
            return buffer[index-stack_buffer_size];
        return stackbuffer[index];
    }

     /**
     * @brief Accesses the first element in the Stackvector.
     * @return  A reference to the first element.
     */
    [[nodiscard]] T& front() { return stackbuffer[0]; }

    /**
     * @brief Accesses the first element in the Stackvector.
     * @return A const reference to the first element.
     */
    [[nodiscard]] const T& front() const { return stackbuffer[0]; }

    /**
     * @brief Accesses the last element in the Stackvector.
     * @return A reference to the last element.
     */
    [[nodiscard]] T& back() {
        if (size > stack_buffer_size)
            return buffer[size-stack_buffer_size-1];
        return stackbuffer[size-1];
    }

    /**
     * @brief Accesses the last element in the Stackvector.
     * @return A const reference to the last element.
     */
    [[nodiscard]] const T& back() const {
        if (size > stack_buffer_size)
            return buffer[size-stack_buffer_size-1];
        return stackbuffer[size-1];
    }

    /**
     * @brief Accesses the element at a specific index with bounds checking.
     * @param index The index of the element to access.
     * @return A const reference to the element at the specified index.
     * @throws VectorExceptions::VectorIndexOutOfRange if the index is out of bounds.
     */
    [[nodiscard]] const T& at(std::size_t index) const {
        if (size <= index)
            throw VectorExceptions::VectorIndexOutOfRange("Stackvector index too large!");
        if (index >= stack_buffer_size)
            return buffer[index-stack_buffer_size];
        return stackbuffer[index];
    }

    /**
     * @brief Returns the current capacity of the Stackvector.
     * @return The capacity of the Stackvector.
     */
    [[nodiscard]] std::size_t capacity() const {
        return _capacity;
    }

    /**
     * @brief Reserves memory to guarantee space for at least new_capacity elements.
     * @param new_capacity The desired capacity.
     *
     * If new_capacity is less than the current capacity, this function does nothing.
     */
    void reserve(std::size_t new_capacity) noexcept {
        if (new_capacity > _capacity) {
            _capacity = new_capacity;
            std::unique_ptr<T[]> new_buffer = std::make_unique<T[]>(_capacity-stack_buffer_size);
            if (buffer.get())
                std::copy(buffer.get(), buffer.get()+size-stack_buffer_size, new_buffer.get());
            buffer = std::move(new_buffer);
        }
    }

    /**
     * @brief Returns the number of elements currently stored in the Stackvector.
     * @return The number of elements in the Stackvector.
     */
    [[nodiscard]] std::size_t len() const {
        return size;
    }

    /**
     * @brief Adds a new element to the end of the Stackvector.
     * @param item The element to add.
     *
     * If the Stackvector is full, it will automatically resize.
     */
    void push_back(T&& item) {
        if (_capacity == size)
            grow();
        if (size >= stack_buffer_size) {
            buffer[size-stack_buffer_size] = item;
            size++;
        }
        else
            stackbuffer[size++] = item;
    }

     /**
     * @brief Adds a copy of an element to the end of the Stackvector.
     * @param item The element to add.
     *
     * If the Stackvector is full, it will automatically resize.
     */
    void push_back(const T& item) {
        if (_capacity == size)
            grow();
        if (size >= stack_buffer_size) {
            buffer[size-stack_buffer_size] = item;
            size++;
        }
        else
            stackbuffer[size++] = item;
    }

    /**
     * @brief Removes the last element from the Stackvector.
     * @return The value of the removed element.
     * @throws VectorExceptions::VectorEmpty if the Stackvector is empty.
     */
    T pop_back() {
        if(size == 0)
            throw VectorExceptions::VectorEmpty("Cannot pop from empty vector!");
        if (size > stack_buffer_size) {
            T temp = buffer[size-stack_buffer_size-1];
            size--;
            return temp;
        }
        return stackbuffer[--size];
    }

    /**
     * @brief Removes the first element from the Stackvector.
     * @return The value of the removed element.
     * @throws VectorExceptions::VectorEmpty if the Stackvector is empty.
     */
    T pop_front() {
        if(size == 0)
            throw VectorExceptions::VectorEmpty("Cannot pop from empty vector!");
        T first = stackbuffer[0];
        std::copy(begin()+1, end(), begin());
        size--;
        return first;
    }

    using iterator = StackVectorIterator<T>;       ///< Defines the iterator type for Stackvector.
    using const_iterator = StackVectorIterator<const T>; ///< Defines the const_iterator type for Stackvector.

     /**
     * @brief Returns an iterator to the beginning of the Stackvector.
     * @return An iterator pointing to the first element.
     */
    iterator begin() {
        if (size <= stack_buffer_size) {
            return iterator(stackbuffer.begin(), stackbuffer.begin()+size,
                        nullptr, nullptr,
                        stackbuffer.begin());
        }
        return iterator(stackbuffer.begin(), stackbuffer.end(),
                        buffer.get(), buffer.get()+size-stack_buffer_size,
                        stackbuffer.begin());
    }

    /**
     * @brief Returns an iterator to the end of the Stackvector.
     * @return An iterator pointing to the position after the last element.
     */
    iterator end() {
        if (size <= stack_buffer_size) {
            return iterator(stackbuffer.begin(), stackbuffer.begin()+size,
                        nullptr, nullptr,
                        stackbuffer.begin()+size);
        }
        return iterator(stackbuffer.begin(), stackbuffer.end(),
                        buffer.get(), buffer.get()+size-stack_buffer_size,
                        buffer.get()+size-stack_buffer_size);
    }

    /**
     * @brief Returns a const_iterator to the beginning of the Stackvector.
     * @return A const_iterator pointing to the first element.
     */
    const_iterator begin() const {
        if (size <= stack_buffer_size) {
            return const_iterator(stackbuffer.cbegin(), stackbuffer.cbegin()+size,
                        nullptr, nullptr,
                        stackbuffer.begin());
        }
        return const_iterator(stackbuffer.cbegin(), stackbuffer.cend(),
                        buffer.get(), buffer.get()+size-stack_buffer_size,
                        stackbuffer.cbegin());
    }

    /**
     * @brief Returns a const_iterator to the end of the Stackvector.
     * @return A const_iterator pointing to the position after the last element.
     */
    const_iterator end() const {
        if (size <= stack_buffer_size) {
            return const_iterator(stackbuffer.cbegin(), stackbuffer.cbegin()+size,
                        nullptr, nullptr,
                        stackbuffer.begin()+size);
        }
        return const_iterator(stackbuffer.cbegin(), stackbuffer.cend(),
                         buffer.get(), buffer.get()+size-stack_buffer_size,
                         buffer.get()+size-stack_buffer_size);
    }

    /**
     * @brief Compares this Stackvector to another Stackvector for equality.
     * @param other The Stackvector to compare to.
     * @return true if the two Stackvectors are equal, false otherwise.
     */
    bool operator==(const Stackvector& other) const {
        return size == other.size && std::ranges::equal(*this, other);
    }

    /**
     * @brief Compares this Stackvector to another Stackvector for ordering.
     * @param other The Stackvector to compare to.
     * @return The result of the comparison.
     */
    std::strong_ordering operator<=>(const Stackvector& other) const {
        if (size != other.size) {
            return size <=> other.size;
        }
        auto ot = other.begin();
        for (auto it = begin(); it != end(); ++it, ++ot) {
            if (*it != *ot) {
                return *it <=> *ot;
            }
        }
        return std::strong_ordering::equal;
    }

    /**
     * @brief Reduces the capacity of the Stackvector to match its size.
     *
     * This function releases any unused memory.
     */
    void shrink_to_fit() {
        if (size <= stack_buffer_size) {
            buffer.reset();
            _capacity = stack_buffer_size;
            return;
        }
        if (size < _capacity) {
            _capacity = size;
            std::unique_ptr<T[]> new_buffer = std::make_unique<T[]>(_capacity-stack_buffer_size);
            std::copy(buffer.get(), buffer.get() + size-stack_buffer_size, new_buffer.get());
            buffer = std::move(new_buffer);
        }
    }

     /**
     * @brief Checks if the Stackvector is empty.
     * @return true if the Stackvector is empty, false otherwise.
     */
    [[nodiscard]] bool empty() const{
        return size == 0;
    }

    /**
     * @brief Removes all elements from the Stackvector.
     *
     * The capacity is reset to the initial stack buffer size.
     */
    void clear() {
        size = 0;
        _capacity = stack_buffer_size;
        buffer.reset();
    }
};

/**
 * @brief Output stream operator for Stackvector.
 *
 * Provides a way to print the contents of a Stackvector to an output stream.
 *
 * @tparam T The type of the elements in the Stackvector.
 * @tparam stack_buffer_size The size of the stack buffer.
 * @param os The output stream.
 * @param vec The Stackvector to print.
 * @return A reference to the output stream.
 */
template <Printable T, std::size_t stack_buffer_size>
std::ostream& operator<<(std::ostream& os, const Stackvector<T, stack_buffer_size>& vec) {
    os << "<";
    if (!vec.empty()) {
        os << vec[0];
        auto ed = vec.end();
        for (auto it = vec.begin()+1;it != ed; ++it) {
            os << ", " << *it;
        }
    }
    os << ">";
    return os;
}

#endif //STACKVECTOR_H
