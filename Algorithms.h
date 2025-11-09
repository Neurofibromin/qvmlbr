/**
 \file Algorithms.h
 \brief Contains general-purpose algorithms.
 */

#ifndef QVMLBR_ALGORITHMS_H
#define QVMLBR_ALGORITHMS_H

#include "Concepts.h"
#include "Fraction.h"
#include <iterator>
#include <algorithm>


/**
 * \brief Computes the power of a number using fast exponentiation.
 *
 * This function calculates base raised to the power of exp efficiently,
 * handling both integer and Fraction types. source: https://stackoverflow.com/a/101613
 *
 * \tparam T The type of the base and the result. Must be an integral type or a Fraction.
 * \param base The base number.
 * \param exp The exponent (non-negative).
 * \return The result of base raised to the power of exp.
 *
 * \require std::is_integral_v<T> || IsFraction<T>::value
 */
template<typename T> requires std::is_integral_v<T> || IsFraction<T>::value
T ipow(T base, std::size_t exp)
{
    T result = 1;
    for (;;)
    {
        if (exp & 1)
            result *= base;
        exp >>= 1;
        if (!exp)
            break;
        base *= base;
    }

    return result;
}

/**
 * \brief Performs a binary search in a sorted range.
 *
 * This function searches for a specific value within a sorted range
 * defined by iterators.
 *
 * \tparam Iterator The type of the iterators.
 * \tparam T The type of the value to search for.
 * \param begin An iterator to the beginning of the sorted range.
 * \param end An iterator to the end of the sorted range.
 * \param value The value to search for.
 * \return An iterator to the element if found, or the 'end' iterator if not found.
 */
template<typename Iterator, typename T>
Iterator BinarySearch(Iterator begin, Iterator end, const T& value) {
    // Ensure the range is valid (begin <= end)
    if (begin >= end) {
        return end; // Value not found, return end iterator
    }

    Iterator low = begin;
    Iterator high = end;

    while (low < high) {
        // Calculate the middle iterator
        auto middle_distance = std::distance(low, high) / 2;
        auto middle = low;
        std::advance(middle, middle_distance);

        // Compare the middle element with the target value
        if (*middle == value) {
            return middle; // Value found at the middle
        }
        if (*middle < value) {
            low = middle + 1; // Search in the right half
        } else {
            high = middle; // Search in the left half (including middle if not equal)
        }
    }

    return end; // Value not found, return end iterator
}

#endif //QVMLBR_ALGORITHMS_H