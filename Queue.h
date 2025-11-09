/**
 * @file Queue.h
 * @brief Defines a dynamically resizable queue data structure.
 *
 * This file contains the implementation of a template-based queue
 * that utilizes a linked list of fixed-size buffers to efficiently
 * manage elements.
 */

#ifndef QVMLBR_QUEUE_H
#define QVMLBR_QUEUE_H

#include <memory>
#include <iostream>
#include "Exceptions.h"
#include "Concepts.h"

/**
 * @brief A fixed-size buffer used internally by the Queue class.
 *
 * This struct manages a contiguous block of memory to store elements
 * of type T. It maintains pointers to the beginning and end of the
 * valid data within the buffer. When the buffer becomes full, the
 * Queue will allocate a new buffer and link it to the current one.
 *
 * @tparam T The type of elements to store in the buffer. Must satisfy
 * the `std::default_initializable` concept.
 * @tparam buffer_size The fixed size of the buffer. Defaults to 256.
 */
template <std::default_initializable T, std::size_t buffer_size = 256>
struct _queue_buffer {
    /// The underlying buffer to store elements.
    std::unique_ptr<T[]> buffer;
    /// Points to the next buffer in the linked list.
    _queue_buffer* after;
    /// Points to the first valid element in the buffer.
    T* first;
    /// Points to the last valid element in the buffer.
    T* last;

    /**
     * @brief Default constructor for the _queue_buffer.
     *
     * Allocates a new buffer of the specified `buffer_size` and
     * initializes the internal pointers to nullptr.
     */
    _queue_buffer() : buffer(new T[buffer_size]), after(nullptr), first(nullptr), last(nullptr) { }

    /// Deleted copy constructor. Instances of _queue_buffer should not be copied.
    _queue_buffer(const _queue_buffer& other) = delete;
    /// Deleted move constructor. Instances of _queue_buffer should not be moved.
    _queue_buffer(_queue_buffer&& other) = delete;
    /// Deleted copy assignment operator. Instances of _queue_buffer should not be copied.
    _queue_buffer& operator=(const _queue_buffer& other) = delete;
    /// Deleted move assignment operator. Instances of _queue_buffer should not be moved.
    _queue_buffer& operator=(_queue_buffer&& other) = delete;

    /**
     * @brief Returns a pointer to the beginning of the underlying buffer.
     * @return A pointer to the first element of the allocated memory.
     */
    T* begin() const { return buffer.get(); }

    /**
     * @brief Returns a pointer to one past the end of the underlying buffer.
     * @return A pointer to the memory location after the last element of the allocated memory.
     */
    T* end() const { return buffer.get() + buffer_size; }

    /**
     * @brief Checks if the buffer is currently full.
     * @return True if the buffer has no more space for new elements, false otherwise.
     */
    [[nodiscard]] bool IsFull() const {
        if (first == nullptr || last == nullptr)
            return false;
        if (last + 1 < end())
            return false;
        return true;
    }

    /**
     * @brief Checks if the buffer is currently empty.
     * @return True if the buffer contains no valid elements, false otherwise.
     */
    [[nodiscard]] bool IsEmpty() const {
        if (first == nullptr)
            return true;
        if (first > last)
            return true;
        return false;
    }

    /**
     * @brief Adds a new element to the end of the buffer.
     * @param other The element to add (copied).
     * @throws QueueExceptions::QueueFull If the buffer is already full.
     */
    void push(const T& other) {
        if (last == nullptr) {
            last = begin();
            first = begin();
            *last = other;
            return;
        }
        if (last + 1 == end())
            throw QueueExceptions::QueueFull("");
        *(last + 1) = other;
        ++last;
    }

    /**
     * @brief Adds a new element to the end of the buffer.
     * @param other The element to add (moved).
     * @throws QueueExceptions::QueueFull If the buffer is already full.
     */
    void push(T&& other) {
        if (last == nullptr) {
            last = begin();
            first = begin();
            *last = other;
            return;
        }
        if (last + 1 == end())
            throw QueueExceptions::QueueFull("");
        *(last+1) = other;
        ++last;
    }

    /**
     * @brief Removes and returns the element from the front of the buffer.
     * @return The element that was at the front of the buffer.
     * @throws QueueExceptions::QueueEmpty If the buffer is empty.
     */
    T pop_start() {
        if (IsEmpty())
            throw QueueExceptions::QueueEmpty("");
        ++first;
        return *(first - 1);
    }
};

/**
 * @brief A dynamically resizable queue data structure.
 *
 * This class implements a queue using a linked list of fixed-size
 * `_queue_buffer` objects. When a buffer becomes full, a new buffer
 * is allocated and linked to the end. When a buffer at the front
 * becomes both full (meaning no more pushes will happen to it) and
 * empty, it is deallocated.
 *
 * @tparam T The type of elements to store in the queue. Must satisfy
 * the `std::default_initializable` concept.
 * @tparam buffer_size The fixed size of each internal buffer. Defaults to 256.
 */
template <std::default_initializable T, std::size_t buffer_size = 256>
class Queue {
private:
    /// Pointer to the first buffer in the queue's linked list.
    _queue_buffer<T, buffer_size>* first;
    /// Pointer to the last buffer in the queue's linked list.
    _queue_buffer<T, buffer_size>* last;

public:
    /**
     * @brief Default constructor for the Queue.
     *
     * Initializes the queue with a single empty buffer.
     */
    Queue() : first(new _queue_buffer<T, buffer_size>) {
        last = first;
    }

    Queue(const Queue& other) = delete;
    Queue(Queue&& other) = delete;
    Queue& operator=(const Queue& other) = delete;
    Queue& operator=(Queue&& other) = delete;

    /**
     * @brief Steal the buffers from other and leave other as an empty queue.
     * @param other The queue where this steals from.
     */
    void rob_from(Queue&& other) {
        clear();
        delete first;
        first = other.first;
        last = other.last;
        other.first = nullptr;
        other.last = nullptr;
        other.last = other.first = new _queue_buffer<T, buffer_size>;
    }


    /**
     * @brief Reinitializes the queue to an empty state.
     *
     * This discards all existing elements and allocates a new initial buffer.
     */
    void clear() {
        // Delete all existing buffers
        while (first != nullptr) {
            _queue_buffer<T, buffer_size>* temp = first->after;
            delete first;
            first = temp;
        }
        // Allocate a new initial buffer
        last = first = new _queue_buffer<T, buffer_size>;
    }

    /**
     * @brief Extends the queue by adding a new empty buffer at the end.
     *
     * This is called when the current last buffer becomes full.
     */
    void extend() {
        last->after = new _queue_buffer<T, buffer_size>;
        last = last->after;
    }

    /**
     * @brief Destroys the front buffer of the queue.
     *
     * This is called when the front buffer becomes both full (no more
     * pushes expected) and empty.
     */
    void destroy_front() {
        auto temp = first->after;
        delete first;
        first = temp;
    }

    /**
     * @brief Adds a new element to the back of the queue.
     * @param arg The element to add (moved).
     */
    void push(T&& arg) {
        if (last->IsFull()) {
            extend();
        }
        last->push(std::forward<T>(arg));
    }

    /**
     * @brief Adds a new element to the back of the queue.
     * @param arg The element to add (copied).
     */
    void push(const T& arg) {
        if (last->IsFull()) {
            extend();
        }
        last->push(arg);
    }

    /**
     * @brief Removes and returns the element from the front of the queue.
     * @return The element that was at the front of the queue.
     * @throws QueueExceptions::QueueEmpty If the queue is empty.
     */
    T pop_start() {
        if (IsEmpty())
            throw QueueExceptions::QueueEmpty("");
        T temp = first->pop_start();
        if (first->IsFull() && first->IsEmpty()) //it can no longer accept new elements and it contains no elements
            destroy_front();
        if (first == nullptr) //whole queue empty
            last = first = new _queue_buffer<T, buffer_size>;
        return temp;
    }

    /**
     * @brief Checks if the queue is currently empty.
     * @return True if the queue contains no elements, false otherwise.
     */
    [[nodiscard]] bool IsEmpty() const {
        return first->IsEmpty();
    }

    /**
     * @brief Returns a pointer to the first buffer in the queue.
     * @return A pointer to the first `_queue_buffer`.
     */
    auto First() const {
        return first;
    }

    /**
     * @brief Returns a pointer to the last buffer in the queue.
     * @return A pointer to the last `_queue_buffer`.
     */
    auto Last() const {
        return last;
    }

    /**
     * @brief Destructor for the Queue.
     *
     * Deallocates all the internal buffers to prevent memory leaks.
     */
    ~Queue() {
        while (first != nullptr) {
            _queue_buffer<T, buffer_size>* temp = first->after;
            delete first;
            first = temp;
        }
        last = nullptr;
    }
};

/**
 * @brief Overloads the output stream operator for the _queue_buffer.
 *
 * Allows printing the contents of a single queue buffer to an output stream.
 *
 * @tparam T The type of elements in the buffer, which must satisfy the `Printable` concept.
 * @tparam buffersize The size of the buffer.
 * @param os The output stream to write to.
 * @param buffer The _queue_buffer object to print.
 * @return A reference to the output stream.
 */
template<Printable T, std::size_t buffersize = 256>
std::ostream& operator<<(std::ostream& os, const _queue_buffer<T, buffersize>& buffer){
    os << '[';
    if (!buffer.IsEmpty()){
        auto it = buffer.first;
        auto ed = buffer.last + 1;
        for (; it != ed; ++it) {
            os << *it;
            if (it + 1 != ed) {
                os << ',';
            }
        }
    }
    os << ']';
    return os;
}

/**
 * @brief Overloads the output stream operator for the Queue.
 *
 * Allows printing the contents of the entire queue to an output stream by
 * iterating through its internal buffers.
 *
 * @tparam T The type of elements in the queue, which must satisfy the `Printable` concept.
 * @tparam buffersize The size of the internal buffers.
 * @param os The output stream to write to.
 * @param queue The Queue object to print.
 * @return A reference to the output stream.
 */
template<Printable T, std::size_t buffersize = 256>
std::ostream& operator<<(std::ostream& os, const Queue<T, buffersize>& queue){
    os << '^';
    if (!queue.IsEmpty()){
        auto fir = queue.First();
        while (fir != nullptr){
            os << *fir;
            if (fir->after != nullptr) {
                os << "->";
            }
            fir = fir->after;
        }
    }
    os << '^';
    return os;
}

#endif //QVMLBR_QUEUE_H