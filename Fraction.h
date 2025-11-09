/**
 * @file Fraction.h
 * @brief Defines the Fraction class for representing rational numbers.
 */

#ifndef QVMLBR_FRACTION_H
#define QVMLBR_FRACTION_H

#include <numeric>
#include <cmath>
#include "Concepts.h"
#include <iostream>
#include <numeric>
#include <cmath>
#include <compare>
#include <concepts>

/**
 * @brief Represents a fraction with an integer numerator and denominator.
 *
 * @tparam T The integer type used for the numerator and denominator.
 * Must satisfy the `std::is_integral` concept.
 */
template <typename T>
requires std::is_integral_v<T>
class Fraction {
public:
    /**
     * @brief The numerator of the fraction.
     */
    T numerator;
    /**
     * @brief The denominator of the fraction.
     */
    T denominator;

    /**
     * @brief Default constructor. Initializes the fraction to 1/1.
     */
    Fraction() : numerator(0), denominator(1) { }

    /**
     * @brief Constructor that initializes the fraction with a given integer numerator
     * and a denominator of 1.
     *
     * @param num The integer value for the numerator.
     */
    Fraction(T num) : numerator(num), denominator(1) { }

    /**
     * @brief Constructor that initializes the fraction with a given numerator and denominator.
     *
     * @param num The integer value for the numerator.
     * @param denom The integer value for the denominator.
     */
    Fraction(T num, T denom) : numerator(num), denominator(denom) { simplify(); }

    /**
     * @brief Calculates the multiplicative inverse (reciprocal) of the fraction.
     *
     * @return A new Fraction object representing the multiplicative inverse.
     */
    [[nodiscard]] Fraction<T> multiplicative_inverse() const {
        if (numerator==0)
            throw std::runtime_error("Cannot take multiplicative inverse if numerator 0!");
        return Fraction<T>{denominator, numerator};
    }

    /**
     * @brief Simplifies the fraction by dividing the numerator and denominator by their greatest common divisor (GCD).
     * Ensures the denominator is positive.
     *
     * @return A reference to the simplified Fraction object.
     */
    Fraction<T> simplify() {
        if (denominator < 0){
            denominator *= -1;
            numerator *= -1;
        }
        auto gcd = std::gcd(numerator, denominator);
        numerator /= gcd;
        denominator /= gcd;
        return *this;
    }

    /**
     * @brief Returns a new simplified Fraction object without modifying the original.
     * Ensures the denominator is positive.
     *
     * @return A new Fraction object representing the simplified fraction.
     */
    Fraction<T> simplified() const {
        auto gcd = std::gcd(numerator, denominator);
        if (denominator < 0){
            gcd *= -1;
        }
        return Fraction<T> {numerator/gcd, denominator / gcd};
    }

    /**
     * @brief Raises the fraction to the power of a non-negative integer exponent.
     *
     * @param exponent The non-negative integer exponent.
     * @return A new Fraction object representing the result of the exponentiation.
     */
    Fraction<T> pow(std::size_t exponent) const {
        return Fraction<T> {static_cast<T>(std::pow(numerator, exponent)), static_cast<T>(std::pow(denominator, exponent))}.simplify();
    }

    /**
     * @brief Adds another Fraction to this Fraction.
     *
     * @param other The Fraction to add.
     * @return A new Fraction object representing the sum.
     */
    Fraction<T> operator+(Fraction<T> other) const {
        auto lcm = std::lcm(denominator, other.denominator);
        auto leftmult = lcm / denominator;
        auto rightmult = lcm/other.denominator;
        return Fraction<T> {numerator*leftmult+other.numerator*rightmult, lcm};
    }

    /**
     * @brief Subtracts another Fraction from this Fraction.
     *
     * @param other The Fraction to subtract.
     * @return A new Fraction object representing the difference.
     *
     * @requires std::signed_integral<T>
     */
    Fraction<T> operator-(Fraction<T> other) const requires std::signed_integral<T> {
        auto lcm = std::lcm(denominator, other.denominator);
        auto leftmult = lcm / denominator;
        auto rightmult = lcm/other.denominator;
        return Fraction<T> {numerator*leftmult-other.numerator*rightmult, lcm};
    }

    Fraction<T> operator-() const requires std::signed_integral<T> {
        return Fraction<T> {-numerator, denominator};
    }

    /**
     * @brief Multiplies this Fraction by another Fraction.
     *
     * @param other The Fraction to multiply by.
     * @return A new Fraction object representing the product.
     */
    Fraction<T> operator*(Fraction<T> other) const {
        return Fraction<T>{numerator*other.numerator, denominator * other.denominator}.simplify();
    }

    /**
     * @brief Multiplies this Fraction by another Fraction and assigns the result to this Fraction.
     *
     * @param other The const Fraction to multiply by.
     * @return A reference to this Fraction after multiplication.
     */
    Fraction<T>& operator*=(const Fraction<T>& other) {
        numerator *= other.numerator;
        denominator *= other.denominator;
        simplify();
        return *this;
    }

    /**
     * @brief Adds another fraction to this fraction in-place.
     *
     * Calculates the sum of this fraction and the `other` fraction,
     * updates this fraction's numerator and denominator with the result,
     * and then simplifies the resulting fraction.
     *
     * @param other The fraction to add to this fraction.
     * @return A reference to this fraction after the addition.
     */
    Fraction<T>& operator+=(const Fraction<T>& other) {
        auto l_lcm = std::lcm(other.denominator, denominator);
        auto left_lcm = l_lcm / denominator;
        auto right_lcm = l_lcm / other.denominator;
        numerator = numerator * left_lcm + other.numerator * right_lcm;
        denominator = l_lcm;
        simplify();
        return *this;
    }

    /**
     * @brief Subtracts another fraction from this fraction in-place.
     *
     * Calculates the difference between this fraction and the `other` fraction,
     * updates this fraction's numerator and denominator with the result,
     * and then simplifies the resulting fraction.
     *
     * @tparam T Must be a signed integral type.
     * @param other The fraction to subtract from this fraction.
     * @return A reference to this fraction after the subtraction.
     *
     * @requires std::signed_integral<T>
     */
    Fraction<T>& operator-=(const Fraction<T>& other) requires std::signed_integral<T> {
        auto l_lcm = std::lcm(other.denominator, denominator);
        auto left_lcm = l_lcm / denominator;
        auto right_lcm = l_lcm / other.denominator;
        numerator = numerator * left_lcm - other.numerator * right_lcm;
        denominator = l_lcm;
        simplify();
        return *this;
    }

    /**
     * @brief Divides this Fraction by another Fraction.
     *
     * @param other The Fraction to divide by.
     * @return A new Fraction object representing the quotient.
     */
    Fraction<T> operator/(const Fraction<T> other) const {  return operator*(other.multiplicative_inverse()); }

    Fraction<T>& operator/=(const Fraction<T>& other) {
        *this = *this / other;
        return *this;
    }

    /**
     * @brief Friend function to add an integer to a Fraction (left-hand operand).
     *
     * @param left The integer to add.
     * @param other The Fraction to add to.
     * @return A new Fraction object representing the sum.
     */
    friend Fraction<T> operator+(T left, Fraction<T>& other){  return Fraction<T> {left} + other; }

    /**
     * @brief Friend function to subtract a Fraction from an integer (left-hand operand).
     *
     * @param left The integer to subtract from.
     * @param other The Fraction to subtract.
     * @return A new Fraction object representing the difference.
     *
     * @requires std::signed_integral<T>
     */
    friend Fraction<T> operator-(T left, Fraction<T>& other) requires std::signed_integral<T> {  return Fraction<T> {left} - other;  }

    /**
     * @brief Friend function to multiply an integer by a Fraction (left-hand operand).
     *
     * @param left The integer to multiply by.
     * @param other The Fraction to multiply.
     * @return A new Fraction object representing the product.
     */
    friend Fraction<T> operator*(T left, Fraction<T>& other){  return Fraction<T> {left} * other;  }

    /**
     * @brief Friend function to divide an integer by a Fraction (left-hand operand).
     *
     * @param left The integer to divide.
     * @param other The Fraction to divide by.
     * @return A new Fraction object representing the quotient.
     */
    friend Fraction<T> operator/(T left, Fraction<T>& other){  return Fraction<T> {left} / other;  }

    /**
     * @brief Defines the spaceship operator for comparing two Fractions.
     *
     * @param other The Fraction to compare with.
     * @return A `std::strong_ordering` value indicating the result of the comparison.
     */
    std::strong_ordering operator<=>(const Fraction<T>& other) const {
        // To compare fractions a/b and c/d, we can compare a*d and c*b.
        T left_compared = numerator * other.denominator;
        T right_compared = other.numerator * denominator;
        return left_compared <=> right_compared;
    }

    /**
     * @brief Defines the equality operator for comparing two Fractions.
     *
     * @param other The Fraction to compare with.
     * @return True if the fractions are equal, false otherwise.
     */
    bool operator==(const Fraction<T>& other) const {
        // Compare the simplified forms of the fractions
        // return (*this <=> other) == std::strong_ordering::equal;
        auto a = simplified();
        auto b = other.simplified();
        return b.numerator == a.numerator && b.denominator == a.denominator;
    }

    explicit operator int() const {
        return numerator / denominator;
    }

    explicit operator long() const {
        return numerator / denominator;
    }


    /**
     * @brief Returns the template parameter type of the Fraction.
     *
     * @return The type T.
     */
    using value_type = T;
};

/**
 * @brief Overloads the output stream operator for printing a fraction.
 *
 * @tparam T The type of elements stored in the fraction.
 * @param ostream The output stream.
 * @param fraction The fraction to print.
 * @return The output stream.
 */
template<Printable T>
std::ostream& operator<<(std::ostream& ostream, const Fraction<T>& fraction) {
    ostream << fraction.numerator << '/' << fraction.denominator;
    return ostream;
}

template <typename T>
requires std::is_integral_v<T>
std::istream& operator>>(std::istream& istream, Fraction<T>& fraction) {
    T num;
    if (istream >> num ) {
        fraction = Fraction<T>{num};
    } else {
        istream.setstate(std::ios::failbit);
    }
    return istream;
}



/**
 * @brief Metafunction to check if a type is an instance of the `Fraction` class.
 *
 * @tparam T The type to check.
 */
template <class T>
struct IsFraction : std::false_type {};

/**
 * @brief Specialization of `IsFraction` for the `Fraction` class.
 *
 * @tparam U The underlying integer type of the `Fraction`.
 */
template <class U>
struct IsFraction<Fraction<U>> : std::true_type {};

/**
 * @brief Concept that checks if a type is either an integer or a `Fraction`.
 *
 * @tparam T The type to check.
 */
template <class T>
concept ExactAritmetic = std::integral<T> || IsFraction<T>::value;

/**
 * @brief constexpr function to check if a type satisfies the `ExactAritmetic` concept.
 *
 * @tparam T The type to check.
 * @return `true` if the type is exact aritmetic, `false` otherwise.
 */
template <typename T>
constexpr bool is_exact_aritmetic() {
    if constexpr (ExactAritmetic<T>) {
        return true;
    } else {
        return false;
    }
}



#endif //QVMLBR_FRACTION_H