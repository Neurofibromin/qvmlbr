#include <gtest/gtest.h>

#include "../Concepts.h"
#include "../Fraction.h"

// Test suite for ExactAritmetic
TEST(IntegerLikeTest, WorksForIntegralTypes) {
    EXPECT_TRUE((ExactAritmetic<short>));
    EXPECT_TRUE((ExactAritmetic<int>));
    EXPECT_TRUE((ExactAritmetic<long>));
    EXPECT_TRUE((ExactAritmetic<long long>));
}

TEST(IntegerLikeTest, WorksForFractionTypes) {
    EXPECT_TRUE((ExactAritmetic<Fraction<short>>));
    EXPECT_TRUE((ExactAritmetic<Fraction<int>>));
    EXPECT_TRUE((ExactAritmetic<Fraction<long>>));
    EXPECT_TRUE((ExactAritmetic<Fraction<long long>>));
}

TEST(IntegerLikeTest, RejectsNonIntegerTypes) {
    EXPECT_FALSE((ExactAritmetic<double>));
    EXPECT_FALSE((ExactAritmetic<float>));
}

// ----------------------
// Constexpr Tests (Evaluated at Compile-Time)
// ----------------------

TEST(IntegerLikeTest, CompileTimeChecks) {
    constexpr bool int_ok = is_exact_aritmetic<int>();
    constexpr bool long_ok = is_exact_aritmetic<long>();
    constexpr bool fraction_int_ok = is_exact_aritmetic<Fraction<int>>();
    constexpr bool fraction_long_ok = is_exact_aritmetic<Fraction<long>>();
    constexpr bool fraction_long_long_ok = is_exact_aritmetic<Fraction<long long>>();
    constexpr bool double_fail = is_exact_aritmetic<double>();

    static_assert(int_ok, "int should be ExactAritmetic");
    static_assert(long_ok, "long should be ExactAritmetic");
    static_assert(fraction_int_ok, "Fraction<int> should be ExactAritmetic");
    static_assert(fraction_long_ok, "Fraction<long> should be ExactAritmetic");
    static_assert(fraction_long_long_ok, "Fraction<long long> should be ExactAritmetic");
    static_assert(!double_fail, "double should NOT be ExactAritmetic");

    EXPECT_TRUE(int_ok);
    EXPECT_TRUE(long_ok);
    EXPECT_TRUE(fraction_int_ok);
    EXPECT_TRUE(fraction_long_ok);
    EXPECT_TRUE(fraction_long_long_ok);
    EXPECT_FALSE(double_fail);
}

// ----------------------
// Helper Structs for Testing
// ----------------------

// A custom type that supports multiplication
struct MultipliableType {
    int value;
    MultipliableType operator*(const MultipliableType&) const { return {}; }
};

// A custom type that does NOT support multiplication
struct NonMultipliableType {};

// A type that supports printing (Printable)
struct PrintableType {
    friend std::ostream& operator<<(std::ostream& os, const PrintableType&) {
        return os;
    }
};

// A type that does NOT support printing
struct NonPrintableType {};

// A type that supports addition (Sum_available)
struct SummableType {
    SummableType operator+(const SummableType&) const { return {}; }
};

// A type that supports multiplication over a field (Multipliable)
struct FieldMultipliableType {
    FieldMultipliableType operator*(int) const { return {}; }
};

// ----------------------
// Unit Tests
// ----------------------

TEST(ConceptsTest, ProductAvailableConcept) {
    EXPECT_TRUE((Product_available<int>));
    EXPECT_TRUE((Product_available<double>));
    EXPECT_TRUE((Product_available<MultipliableType>));
    EXPECT_FALSE((Product_available<NonMultipliableType>));
}

TEST(ConceptsTest, PrintableConcept) {
    EXPECT_TRUE((Printable<int>));
    EXPECT_TRUE((Printable<double>));
    EXPECT_TRUE((Printable<std::string>));
    EXPECT_TRUE((Printable<PrintableType>));
    EXPECT_FALSE((Printable<NonPrintableType>));
}

TEST(ConceptsTest, SumAvailableConcept) {
    EXPECT_TRUE((Sum_available<int>));
    EXPECT_TRUE((Sum_available<double>));
    EXPECT_TRUE((Sum_available<SummableType>));
    EXPECT_FALSE((Sum_available<NonMultipliableType>));  // No addition defined
}

TEST(ConceptsTest, MultipliableConcept) {
    EXPECT_TRUE((Multipliable<int>));
    EXPECT_TRUE((Multipliable<double>));
    EXPECT_TRUE((Multipliable<FieldMultipliableType>));
    EXPECT_FALSE((Multipliable<MultipliableType>)); // Multiplication is `T * T`, not `T * int`
    EXPECT_FALSE((Multipliable<NonMultipliableType>));
}


// ----------------------
// Constexpr Tests (Evaluated at Compile-Time)
// ----------------------

TEST(ConceptsTest, CompileTimeChecks) {
    static_assert(Product_available<int>);
    static_assert(Product_available<double>);
    static_assert(Product_available<MultipliableType>);
    static_assert(!Product_available<NonMultipliableType>);

    static_assert(Printable<int>);
    static_assert(Printable<std::string>);
    static_assert(Printable<PrintableType>);
    static_assert(!Printable<NonPrintableType>);

    static_assert(Sum_available<int>);
    static_assert(Sum_available<double>);
    static_assert(Sum_available<SummableType>);
    static_assert(!Sum_available<NonMultipliableType>);

    static_assert(Multipliable<int>);
    static_assert(Multipliable<double>);
    static_assert(Multipliable<FieldMultipliableType>);
    static_assert(!Multipliable<MultipliableType>);
    static_assert(!Multipliable<NonMultipliableType>);
}