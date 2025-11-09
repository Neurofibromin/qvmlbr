#include <gtest/gtest.h>
#include "../Stackvector.h"
#include "../Exceptions.h"

#include <stdexcept>
#include <sstream>

template <typename T>
class StackVectorTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

using StackVectorTypes = ::testing::Types<int, double, char, long, float>;
TYPED_TEST_SUITE(StackVectorTests, StackVectorTypes);

const size_t STACK_BUFFER_SIZE = 16; // Use the default stack buffer size

TYPED_TEST(StackVectorTests, DefaultConstructor) {
    Stackvector<TypeParam> vec;
    EXPECT_EQ(0, vec.len());
    EXPECT_EQ(STACK_BUFFER_SIZE, vec.capacity());
}

TYPED_TEST(StackVectorTests, InitializerListConstructor_WithinStackBuffer) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    EXPECT_EQ(5, vec.len());
    EXPECT_EQ(STACK_BUFFER_SIZE, vec.capacity());
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(static_cast<TypeParam>(i + 1), vec[i]);
    }
}

TYPED_TEST(StackVectorTests, InitializerListConstructor_ExceedsStackBuffer) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};
    EXPECT_EQ(17, vec.len());
    EXPECT_EQ(STACK_BUFFER_SIZE + 17 - STACK_BUFFER_SIZE, vec.capacity());
    for (int i = 0; i < 17; ++i) {
        EXPECT_EQ(static_cast<TypeParam>(i + 1), vec[i]);
    }
}

TYPED_TEST(StackVectorTests, SizeAndValueConstructor) {
    Stackvector<TypeParam> vec(10, 5);
    EXPECT_EQ(10, vec.len());
    EXPECT_EQ(16, vec.capacity());
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(static_cast<TypeParam>(5), vec[i]);
    }
}

TYPED_TEST(StackVectorTests, CopyConstructor) {
    Stackvector<TypeParam> vec1{1, 2, 3, 4, 5};
    Stackvector<TypeParam> vec2 = vec1;
    EXPECT_EQ(5, vec2.len());
    EXPECT_EQ(STACK_BUFFER_SIZE, vec2.capacity());
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(vec1[i], vec2[i]);
    }
}

TYPED_TEST(StackVectorTests, MoveConstructor) {
    Stackvector<TypeParam> vec1{1, 2, 3, 4, 5};
    Stackvector<TypeParam> vec2 = std::move(vec1);
    EXPECT_EQ(5, vec2.len());
    // After move, vec1's shouldn't be accessed
    EXPECT_EQ(5, vec2.len());
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(static_cast<TypeParam>(i + 1), vec2[i]);
    }
}

TYPED_TEST(StackVectorTests, CopyAssignment) {
    Stackvector<TypeParam> vec1{1, 2, 3};
    Stackvector<TypeParam> vec2{4, 5, 6, 7};
    vec2 = vec1;
    EXPECT_EQ(3, vec2.len());
    EXPECT_EQ(STACK_BUFFER_SIZE, vec2.capacity());
    for (int i = 0; i < 3; ++i) {
        EXPECT_EQ(vec1[i], vec2[i]);
    }
}

TYPED_TEST(StackVectorTests, MoveAssignment) {
    Stackvector<TypeParam> vec1{1, 2, 3};
    Stackvector<TypeParam> vec2{4, 5, 6, 7};
    vec2 = std::move(vec1);
    EXPECT_EQ(3, vec2.len());
    // After move, vec1's state is valid but shouldn't be accessed
    for (int i = 0; i < 3; ++i) {
        EXPECT_EQ(static_cast<TypeParam>(i + 1), vec2[i]);
    }
}

TYPED_TEST(StackVectorTests, Swap) {
    Stackvector<TypeParam> vec1{1, 2, 3};
    Stackvector<TypeParam> vec2{4, 5, 6, 7};
    swap(vec1, vec2);
    EXPECT_EQ(3, vec2.len());
    EXPECT_EQ(4, vec1.len());
    for (int i = 0; i < 3; ++i) {
        EXPECT_EQ(static_cast<TypeParam>(i + 1), vec2[i]);
    }
    for (int i = 0; i < 4; ++i) {
        EXPECT_EQ(static_cast<TypeParam>(i + 4), vec1[i]);
    }
}

TYPED_TEST(StackVectorTests, PushBack_WithinStackBuffer) {
    Stackvector<TypeParam> vec;
    for (int i = 0; i < 5; ++i) {
        vec.push_back(i + 1);
        EXPECT_EQ(i + 1, vec.len());
        EXPECT_EQ(STACK_BUFFER_SIZE, vec.capacity());
        EXPECT_EQ(static_cast<TypeParam>(i + 1), vec[i]);
    }
}

TYPED_TEST(StackVectorTests, PushBack_ExceedsStackBuffer) {
    Stackvector<TypeParam> vec;
    for (int i = 0; i < STACK_BUFFER_SIZE + 5; ++i) {
        vec.push_back(i + 1);
        EXPECT_EQ(i + 1, vec.len());
        EXPECT_GE(vec.capacity(), STACK_BUFFER_SIZE);
        EXPECT_EQ(static_cast<TypeParam>(i + 1), vec[i]);
    }
}

TYPED_TEST(StackVectorTests, PopBack_NotEmpty) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    EXPECT_EQ(5, vec.len());
    TypeParam val = vec.pop_back();
    EXPECT_EQ(4, vec.len());
    EXPECT_EQ(static_cast<TypeParam>(5), val);
    EXPECT_EQ(static_cast<TypeParam>(4), vec.back());
}

TYPED_TEST(StackVectorTests, PopBack_Empty) {
    Stackvector<TypeParam> vec;
    EXPECT_THROW(vec.pop_back(), VectorExceptions::VectorEmpty);
}

TYPED_TEST(StackVectorTests, PopFront_NotEmpty) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    EXPECT_EQ(5, vec.len());
    TypeParam val = vec.pop_front();
    EXPECT_EQ(4, vec.len());
    EXPECT_EQ(static_cast<TypeParam>(1), val);
    EXPECT_EQ(static_cast<TypeParam>(2), vec.front());
}

TYPED_TEST(StackVectorTests, PopFront_Empty) {
    Stackvector<TypeParam> vec;
    EXPECT_THROW(vec.pop_front(), VectorExceptions::VectorEmpty);
}

TYPED_TEST(StackVectorTests, Front) {
    Stackvector<TypeParam> vec{1, 2, 3};
    EXPECT_EQ(static_cast<TypeParam>(1), vec.front());
}

TYPED_TEST(StackVectorTests, Back) {
    Stackvector<TypeParam> vec{1, 2, 3};
    EXPECT_EQ(static_cast<TypeParam>(3), vec.back());
}

TYPED_TEST(StackVectorTests, At_ValidIndex) {
    Stackvector<TypeParam> vec{1, 2, 3};
    EXPECT_EQ(static_cast<TypeParam>(2), vec.at(1));
}

TYPED_TEST(StackVectorTests, At_InvalidIndex) {
    Stackvector<TypeParam> vec{1, 2, 3};
    EXPECT_THROW(vec.at(5), VectorExceptions::VectorIndexOutOfRange);
}

TYPED_TEST(StackVectorTests, Capacity) {
    Stackvector<TypeParam> vec;
    EXPECT_EQ(STACK_BUFFER_SIZE, vec.capacity());
    vec.push_back(1);
    EXPECT_EQ(STACK_BUFFER_SIZE, vec.capacity());
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    vec.push_back(1);
    EXPECT_EQ(16, vec.capacity());
    vec.push_back(1);
    EXPECT_EQ(32, vec.capacity());
}

TYPED_TEST(StackVectorTests, Reserve_Larger) {
    Stackvector<TypeParam> vec;
    vec.reserve(2 * STACK_BUFFER_SIZE);
    EXPECT_GE(vec.capacity(), 2 * STACK_BUFFER_SIZE);
}

TYPED_TEST(StackVectorTests, Reserve_Smaller) {
    Stackvector<TypeParam> vec;
    vec.reserve(STACK_BUFFER_SIZE / 2);
    EXPECT_GE(vec.capacity(), STACK_BUFFER_SIZE); // capacity should not decrease below initial
}

TYPED_TEST(StackVectorTests, Len) {
    Stackvector<TypeParam> vec;
    EXPECT_EQ(0, vec.len());
    vec.push_back(1);
    EXPECT_EQ(1, vec.len());
    vec.push_back(2);
    EXPECT_EQ(2, vec.len());
}

TYPED_TEST(StackVectorTests, Empty) {
    Stackvector<TypeParam> vec;
    EXPECT_TRUE(vec.empty());
    vec.push_back(1);
    EXPECT_FALSE(vec.empty());
    vec.pop_back();
    EXPECT_TRUE(vec.empty());
}

TYPED_TEST(StackVectorTests, Clear) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    vec.clear();
    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(0, vec.len());
    EXPECT_EQ(STACK_BUFFER_SIZE, vec.capacity());
}

TYPED_TEST(StackVectorTests, ShrinkToFit) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    vec.shrink_to_fit();
    EXPECT_EQ(10, vec.len());
    EXPECT_EQ(16, vec.capacity());

    Stackvector<TypeParam> vec2{1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20};
    vec2.shrink_to_fit();
    EXPECT_EQ(20, vec2.len());
    EXPECT_EQ(20, vec2.capacity());

    Stackvector<TypeParam> vec3{1,2,3};
    vec3.shrink_to_fit();
    EXPECT_EQ(3, vec3.len());
    EXPECT_EQ(STACK_BUFFER_SIZE, vec3.capacity());
}

// Iterator Tests
TYPED_TEST(StackVectorTests, Iterator_Begin_End) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    auto it = vec.begin();
    EXPECT_EQ(static_cast<TypeParam>(1), *it);
    it++;
    EXPECT_EQ(static_cast<TypeParam>(2), *it);
    auto endIt = vec.end();
    --endIt;
    EXPECT_EQ(static_cast<TypeParam>(5), *endIt);
}

TYPED_TEST(StackVectorTests, Iterator_PlusMinus) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    auto it = vec.begin();
    auto it2 = it + 2;
    EXPECT_EQ(static_cast<TypeParam>(3), *it2);
    it2 -= 1;
    EXPECT_EQ(static_cast<TypeParam>(2), *it2);
}

TYPED_TEST(StackVectorTests, Iterator_Difference) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    auto begin = vec.begin();
    auto end = vec.end();
    EXPECT_EQ(5, end - begin);
    EXPECT_EQ(-5, begin - end);
}

TYPED_TEST(StackVectorTests, Iterator_Compare) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    auto begin = vec.begin();
    auto end = vec.end();
    EXPECT_TRUE(begin < end);
    EXPECT_FALSE(begin > end);
    EXPECT_TRUE(begin == begin);
    EXPECT_FALSE(begin == end);
}

TYPED_TEST(StackVectorTests, Iterator_OutOfRange) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    auto it = vec.begin();
    EXPECT_NO_THROW(auto a = *it); // this does not throw
    ++it;
    EXPECT_NO_THROW(auto b = *it); // this does not throw
    EXPECT_THROW(it += 10, IteratorExceptions::IteratorOutOfRange); // this does throw
}

TYPED_TEST(StackVectorTests, Iterator_PlusEquals) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    auto it = vec.begin();
    it += 2;
    EXPECT_EQ(static_cast<TypeParam>(3), *it);
}

TYPED_TEST(StackVectorTests, Iterator_MinusEquals) {
    Stackvector<TypeParam> vec{1, 2, 3, 4, 5};
    auto it = vec.end();
    it -= 2;
    EXPECT_EQ(static_cast<TypeParam>(4), *it);
}

TYPED_TEST(StackVectorTests, Iterator_PreIncrement) {
    Stackvector<TypeParam> vec{1, 2, 3};
    auto it = vec.begin();
    EXPECT_EQ(static_cast<TypeParam>(2), *(++it));
}

TYPED_TEST(StackVectorTests, Iterator_PostIncrement) {
    Stackvector<TypeParam> vec{1, 2, 3};
    auto it = vec.begin();
    EXPECT_EQ(static_cast<TypeParam>(1), *(it++));
    EXPECT_EQ(static_cast<TypeParam>(2), *it);
}

TYPED_TEST(StackVectorTests, Iterator_PreDecrement) {
    Stackvector<TypeParam> vec{1, 2, 3};
    auto it = vec.end();
    --it;
    EXPECT_EQ(static_cast<TypeParam>(2), *(--it));
    EXPECT_EQ(static_cast<TypeParam>(1), *(--it));
}

TYPED_TEST(StackVectorTests, Iterator_PostDecrement) {
    Stackvector<TypeParam> vec{1, 2, 3};
    auto it = vec.end();
    --it;
    EXPECT_EQ(static_cast<TypeParam>(3), *(it--));
    EXPECT_EQ(static_cast<TypeParam>(2), *it);
}

TYPED_TEST(StackVectorTests, OperatorStar) {
    Stackvector<TypeParam> vec{1, 2, 3};
    auto it = vec.begin();
    EXPECT_EQ(static_cast<TypeParam>(1), *it);
}