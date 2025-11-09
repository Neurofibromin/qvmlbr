/**
\file Concepts.h
 \brief Contains concepts for type restrictions.
 */

#ifndef QVMLBR_CONCEPTS_H
#define QVMLBR_CONCEPTS_H

#include <iostream>
/*// no longer needed as fraction concepts have been moved to Fraction.h
 * #include "Fraction.h"
 * forward declaration of fraction
template <typename T>
requires std::is_integral_v<T>
class Fraction;*/
/**
 * @brief Concept to check if a type supports multiplication.
 * @tparam T The type to check.
 */
template <class T>
concept Product_available = requires(T b, T a)
{
    b * a;
};

/**
 * @brief Concept to check if a type supports printing to std::cout.
 * @tparam T The type to check.
 */
template <typename T>
concept Printable = requires(const T &x) {
    { std::cout << x } -> std::same_as<std::ostream&>;
};

/**
 * @brief Concept to check if a type supports addition.
 * @tparam T The type to check.
 */
template <class T>
concept Sum_available = requires(T b, T a)
{
    b + a;
};

/**
 * @brief Concept to check if a type supports multiplication over field.
 * @tparam T The type to check.
 */
template <class T>
concept Multipliable = requires(T b, int a)
{
    b * a;
};

#endif //QVMLBR_CONCEPTS_H