#include <gtest/gtest.h>
#include "../Vector.h"

// Basic Construction
TEST(VectorIntTest, DefaultConstructor) {
    Vector<int> vec;
    EXPECT_EQ(vec.capacity(), 0);
}

TEST(VectorIntTest, InitializerListConstructor) {
    Vector<int> vec = {1, 2, 3, 4};
    EXPECT_EQ(vec.capacity(), 4);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 2);
    EXPECT_EQ(vec[2], 3);
    EXPECT_EQ(vec[3], 4);
}

// Copy Constructor
TEST(VectorIntTest, CopyConstructor) {
    Vector<int> vec1 = {10, 20, 30};
    Vector<int> vec2 = vec1;  // Copy constructor

    EXPECT_EQ(vec1.capacity(), vec2.capacity());
    EXPECT_EQ(vec1[0], vec2[0]);
    EXPECT_EQ(vec1[1], vec2[1]);
    EXPECT_EQ(vec1[2], vec2[2]);
}

// Move Constructor
TEST(VectorIntTest, MoveConstructor) {
    Vector<int> vec1 = {5, 6, 7};
    Vector<int> vec2 = std::move(vec1); // Move constructor

    EXPECT_EQ(vec2[0], 5);
    EXPECT_EQ(vec2[1], 6);
    EXPECT_EQ(vec2[2], 7);
}

// Copy Assignment Operator
TEST(VectorIntTest, CopyAssignment) {
    Vector<int> vec1 = {1, 2, 3};
    Vector<int> vec2 = vec1;  // Copy assignment

    EXPECT_EQ(vec1.capacity(), vec2.capacity());
    EXPECT_EQ(vec1[0], vec2[0]);
    EXPECT_EQ(vec1[1], vec2[1]);
    EXPECT_EQ(vec1[2], vec2[2]);
}

// Move Assignment Operator
TEST(VectorIntTest, MoveAssignment) {
    Vector<int> vec1 = {10, 20, 30};
    Vector<int> vec2 = std::move(vec1); // Move assignment

    EXPECT_EQ(vec2[0], 10);
    EXPECT_EQ(vec2[1], 20);
    EXPECT_EQ(vec2[2], 30);
}

// push_back() should grow the capacity properly
TEST(VectorIntTest, PushBack) {
    Vector<int> vec;

    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    vec.push_back(4);

    EXPECT_EQ(vec.capacity(), 4);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 2);
    EXPECT_EQ(vec[2], 3);
    EXPECT_EQ(vec[3], 4);

    vec.push_back(5); // Should trigger second growth to 8

    EXPECT_EQ(vec.capacity(), 8);
    EXPECT_EQ(vec[4], 5);
}

// pop_back() should return the last item and reduce the size
TEST(VectorIntTest, PopBack) {
    Vector<int> vec = {10, 20, 30};

    EXPECT_EQ(vec.pop_back(), 30);
    EXPECT_EQ(vec.len(), 2);
    EXPECT_EQ(vec.pop_back(), 20);
    EXPECT_EQ(vec.len(), 1);
    EXPECT_EQ(vec.pop_back(), 10);
    EXPECT_EQ(vec.len(), 0);
}

// pop_back() on empty vector should throw
TEST(VectorIntTest, PopBackThrowsWhenEmpty) {
    Vector<int> vec;
    EXPECT_THROW(vec.pop_back(), std::out_of_range);
}

// Element Access Tests
TEST(VectorIntTest, ElementAccess) {
    Vector<int> vec = {100, 200, 300};

    EXPECT_EQ(vec.front(), 100);
    EXPECT_EQ(vec.back(), 300);
    EXPECT_EQ(vec.at(1), 200);
}

// at() should throw on out-of-range access
TEST(VectorIntTest, AtThrowsOnOutOfBounds) {
    Vector<int> vec = {1, 2, 3};

    EXPECT_NO_THROW(vec.at(2)); // Last valid index
    EXPECT_THROW(vec.at(3), std::out_of_range); // Out of range
}

// Swap Function
TEST(VectorIntTest, SwapFunction) {
    Vector<int> vec1 = {1, 2, 3, 4};
    Vector<int> vec2 = {10, 20, 30};

    swap(vec1, vec2);

    EXPECT_EQ(vec1[0], 10);
    EXPECT_EQ(vec1[1], 20);
    EXPECT_EQ(vec1[2], 30);
    EXPECT_EQ(vec1.len(), 3);

    EXPECT_EQ(vec2[0], 1);
    EXPECT_EQ(vec2[1], 2);
    EXPECT_EQ(vec2[2], 3);
    EXPECT_EQ(vec2[3], 4);
    EXPECT_EQ(vec2.len(), 4);
}

// Ensure unique_ptr memory ownership is handled properly
TEST(VectorIntTest, UniquePointerTransfer) {
    Vector<int> vec1 = {1, 2, 3};
    Vector<int> vec2 = std::move(vec1);  // Move assignment should transfer ownership

    EXPECT_EQ(vec2[0], 1);
    EXPECT_EQ(vec2[1], 2);
    EXPECT_EQ(vec2[2], 3);
}

// Grow function correctness test
TEST(VectorIntTest, GrowFunction) {
    Vector<int> vec;
    EXPECT_EQ(vec.capacity(), 0);

    vec.push_back(10);
    EXPECT_EQ(vec.capacity(), 4);

    for (std::size_t i = 0; i < 4; ++i)
        vec.push_back(i);

    EXPECT_EQ(vec.capacity(), 8);
}

TEST(VectorIntTest, DotProduct) {
    Vector<int> vec1 = { 1, 2, 3};
    Vector<int> vec2 = { 1, 2, 3};
    int pr1 = vec1 * vec2;
    EXPECT_EQ(pr1, 1+4+9);

    Vector<int> vec3 = { 20, 10, 8};
    Vector<int> vec4 = { 6, 2, 3};
    int pr2 = vec3 * vec4;
    EXPECT_EQ(pr2, 120+20+24);

    Vector<int> vec5 = { 1, 2, 3};
    Vector<int> vec6 = { 1, 2};
    EXPECT_THROW( { int a = vec5 * vec6; } , std::invalid_argument); // Incompatible dimensions
}

TEST(VectorStringTest, InitializerListConstructor) {
    Vector<std::string> vec = {"hello", "world", "!"};
    EXPECT_EQ(vec.capacity(), 3);
    EXPECT_EQ(vec[0], "hello");
    EXPECT_EQ(vec[1], "world");
    EXPECT_EQ(vec[2], "!");
}

TEST(VectorStringTest, PushBack) {
    Vector<std::string> vec;
    vec.push_back("test");
    EXPECT_EQ(vec[0],"test");
}

TEST(VectorStringTest, CopyConstructor) {
    Vector<std::string> vec1 = {"one", "two"};
    Vector<std::string> vec2 = vec1;
    EXPECT_EQ(vec1.capacity(), vec2.capacity());
    EXPECT_EQ(vec1[0], vec2[0]);
    EXPECT_EQ(vec1[1], vec2[1]);
}

// Double Vector Tests
TEST(VectorDoubleTest, InitializerListConstructor) {
    Vector<double> vec = {1.1, 2.2, 3.3};
    EXPECT_EQ(vec.capacity(), 3);
    EXPECT_DOUBLE_EQ(vec[0], 1.1);
    EXPECT_DOUBLE_EQ(vec[1], 2.2);
    EXPECT_DOUBLE_EQ(vec[2], 3.3);
}

TEST(VectorDoubleTest, PushBack) {
    Vector<double> vec;
    vec.push_back(3.14);
    EXPECT_DOUBLE_EQ(vec[0], 3.14);
}

TEST(VectorDoubleTest, DotProduct) {
    Vector<double> vec1 = { 1, 2, 3};
    Vector<double> vec2 = { 1, 2, 3};
    double pr1 = vec1 * vec2;
    EXPECT_EQ(pr1, 1+4+9);

    Vector<double> vec3 = { 20, 10, 8};
    Vector<double> vec4 = { 6, 2, 3};
    double pr2 = vec3 * vec4;
    EXPECT_EQ(pr2, 120+20+24);

    Vector<double> vec7 = { 2.5, 10, 8};
    Vector<double> vec8 = { 6, 1.2, 3};
    const double pr3 = vec7 * vec8;
    EXPECT_EQ(pr3, 15+12+24);

    const Vector<double> vec5 = { 1, 2, 3};
    Vector<double> vec6 = { 1, 2};
    EXPECT_THROW( { double a = vec5 * vec6; } , std::invalid_argument); // Incompatible dimensions
}