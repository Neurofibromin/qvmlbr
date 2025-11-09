/**
 * @file Pair.h
 * @brief Defines a simple template class for representing pairs of values.
 *
 * This file provides the `Pair` template class, which can hold two values
 * of potentially different types. It includes constructors, accessors,
 * comparison operators, and output stream support.
 */

#ifndef QVMLBR_PAIR_H
#define QVMLBR_PAIR_H

#include <iostream>
#include "Concepts.h"
#include <utility>

/**
 * @brief A template class representing a pair of two values of potentially different types.
 *
 * This class provides a simple way to store and access two related values.
 * It includes default and parameterized constructors, move semantics,
 * accessors for the first and second elements, and support for spaceship
 * comparison and output streaming if the element types are `Printable`.
 *
 * @tparam T The type of the first element in the pair.
 * @tparam U The type of the second element in the pair.
 */
template<typename T, typename U> class Pair {
public:
    /// The first element of the pair.
    T one;

    /// The second element of the pair.
    U other;
    /**
     * @brief Default constructor for the Pair.
     *
     * Initializes the first and second elements with their default-constructed values.
     */
    Pair() = default;

    /**
     * @brief Constructor to initialize the members of the Pair.
     *
     * @param first The initial value for the first element.
     * @param second The initial value for the second element.
     */
    Pair(const T& first, const U& second) : one(first), other(second) {}

    /**
     * @brief Move constructor for the Pair.
     *
     * Initializes the members by moving from the provided Pair.
     *
     * @param first The rvalue reference to the initial value for the first element.
     * @param second The rvalue reference to the initial value for the second element.
     */
    Pair(T&& first, U&& second) : one(std::move(first)), other(std::move(second)) {}

    // Copy and move operations
    Pair(const Pair& other) = default;
    Pair(Pair&& other) noexcept = default;
    Pair& operator=(const Pair& other) = default;
    Pair& operator=(Pair&& other) noexcept = default;

    // Accessors
    [[nodiscard]] T& first() { return one; }
    [[nodiscard]] U& second() { return other; }
    [[nodiscard]] const T& first() const { return one; }
    [[nodiscard]] const U& second() const { return other; }

    /**
     * @brief Spaceship comparison operator for the Pair.
     *
     * Allows comparing two Pair objects lexicographically based on their
     * first and then second elements. Requires the element types to support
     * the spaceship operator (`<=>`).
     *
     * @param rhs The right-hand side Pair object to compare with.
     * @return The result of the comparison.
     */
    auto operator<=>(const Pair& rhs) const = default;
};

/**
 * @brief Deduction guide for the Pair template class.
 *
 * Allows for the creation of `Pair` objects without explicitly specifying
 * the template arguments when the types can be deduced from the constructor arguments.
 *
 * @tparam T1 The type of the first argument.
 * @tparam T2 The type of the second argument.
 * @return A `Pair` object with the deduced template arguments.
 */
template<class T1, class T2>
Pair(T1, T2) -> Pair<T1, T2>;

/**
 * @brief Overloads the output stream operator for the Pair class.
 *
 * Enables printing `Pair` objects to an output stream in the format "<first, second>".
 * Requires that both the first and second element types satisfy the `Printable` concept.
 *
 * @tparam T The type of the first element, which must satisfy the `Printable` concept.
 * @tparam U The type of the second element, which must satisfy the `Printable` concept.
 * @param os The output stream to write to.
 * @param pair The Pair object to print.
 * @return A reference to the output stream.
 */
template <Printable T, Printable U>
std::ostream& operator<<(std::ostream& os, const Pair<T, U>& pair) {
    os << "<";
    os << pair.first();
    os << ", " << pair.second();
    os << ">";
    return os;
}

#endif //QVMLBR_PAIR_H