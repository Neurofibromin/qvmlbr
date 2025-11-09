#include <gtest/gtest.h>
#include "../Queue.h"
#include "../Exceptions.h"

#include <stdexcept>
#include <sstream>

template <typename T>
class QueueBufferTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

using QueueBufferTypes = ::testing::Types<int, double, char, long, float>;
TYPED_TEST_SUITE(QueueBufferTests, QueueBufferTypes);

TYPED_TEST(QueueBufferTests, DefaultConstructor) {
    EXPECT_NO_THROW(_queue_buffer<TypeParam> buffer;);
}

TYPED_TEST(QueueBufferTests, PushOneElement) {
    _queue_buffer<TypeParam> buffer;
    TypeParam value = static_cast<TypeParam>(10);
    buffer.push(value);
    EXPECT_FALSE(buffer.IsEmpty());
}

TYPED_TEST(QueueBufferTests, IsEmptyInitially) {
    _queue_buffer<TypeParam> buffer;
    EXPECT_TRUE(buffer.IsEmpty());
}

TYPED_TEST(QueueBufferTests, IsFullWhenFull) {
    _queue_buffer<TypeParam, 3> buffer;
    buffer.push(static_cast<TypeParam>(1));
    buffer.push(static_cast<TypeParam>(2));
    buffer.push(static_cast<TypeParam>(3));
    EXPECT_TRUE(buffer.IsFull());
}

TYPED_TEST(QueueBufferTests, IsNotEmptyAfterPush) {
    _queue_buffer<TypeParam> buffer;
    buffer.push(static_cast<TypeParam>(5));
    EXPECT_FALSE(buffer.IsEmpty());
}

TYPED_TEST(QueueBufferTests, PopStartSingleElement) {
    _queue_buffer<TypeParam> buffer;
    TypeParam value = static_cast<TypeParam>(20);
    buffer.push(value);
    ASSERT_FALSE(buffer.IsEmpty());
    TypeParam popped_value = buffer.pop_start();
    EXPECT_EQ(popped_value, value);
    EXPECT_TRUE(buffer.IsEmpty());
}

TYPED_TEST(QueueBufferTests, PopStartMultipleElements) {
    _queue_buffer<TypeParam, 3> buffer;
    buffer.push(static_cast<TypeParam>(1));
    buffer.push(static_cast<TypeParam>(2));
    buffer.push(static_cast<TypeParam>(3));
    ASSERT_FALSE(buffer.IsEmpty());
    EXPECT_EQ(buffer.pop_start(), static_cast<TypeParam>(1));
    EXPECT_EQ(buffer.pop_start(), static_cast<TypeParam>(2));
    EXPECT_EQ(buffer.pop_start(), static_cast<TypeParam>(3));
    EXPECT_TRUE(buffer.IsEmpty());
}

TYPED_TEST(QueueBufferTests, PushExceedsCapacityThrowsQueueFull) {
    _queue_buffer<TypeParam, 2> buffer;
    buffer.push(static_cast<TypeParam>(1));
    buffer.push(static_cast<TypeParam>(2));
    EXPECT_THROW(buffer.push(static_cast<TypeParam>(3)), QueueExceptions::QueueFull);
}

TYPED_TEST(QueueBufferTests, PopFromEmptyThrowsQueueEmpty) {
    _queue_buffer<TypeParam> buffer;
    EXPECT_THROW(buffer.pop_start(), QueueExceptions::QueueEmpty);
}

template <typename T>
class QueueTests : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TYPED_TEST_SUITE(QueueTests, QueueBufferTypes);

TYPED_TEST(QueueTests, DefaultConstructor) {
    EXPECT_NO_THROW(Queue<TypeParam> queue;);
}

TYPED_TEST(QueueTests, PushOneElement) {
    Queue<TypeParam> queue;
    TypeParam value = static_cast<TypeParam>(10);
    queue.push(value);
    EXPECT_FALSE(queue.IsEmpty());
}

TYPED_TEST(QueueTests, IsEmptyInitially) {
    Queue<TypeParam> queue;
    EXPECT_TRUE(queue.IsEmpty());
}

TYPED_TEST(QueueTests, IsNotEmptyAfterPush) {
    Queue<TypeParam> queue;
    queue.push(static_cast<TypeParam>(5));
    EXPECT_FALSE(queue.IsEmpty());
}

TYPED_TEST(QueueTests, PopStartSingleElement) {
    Queue<TypeParam> queue;
    TypeParam value = static_cast<TypeParam>(20);
    queue.push(value);
    ASSERT_FALSE(queue.IsEmpty());
    TypeParam popped_value = queue.pop_start();
    EXPECT_EQ(popped_value, value);
    EXPECT_TRUE(queue.IsEmpty());
}

TYPED_TEST(QueueTests, PopStartMultipleElementsNoOverflow) {
    Queue<TypeParam, 3> queue;
    queue.push(static_cast<TypeParam>(1));
    queue.push(static_cast<TypeParam>(2));
    queue.push(static_cast<TypeParam>(3));
    ASSERT_FALSE(queue.IsEmpty());
    EXPECT_EQ(queue.pop_start(), static_cast<TypeParam>(1));
    EXPECT_EQ(queue.pop_start(), static_cast<TypeParam>(2));
    EXPECT_EQ(queue.pop_start(), static_cast<TypeParam>(3));
    EXPECT_TRUE(queue.IsEmpty());
}

TYPED_TEST(QueueTests, PushMultipleElementsWithOverflow) {
    Queue<TypeParam, 2> queue;
    queue.push(static_cast<TypeParam>(1));
    queue.push(static_cast<TypeParam>(2));
    queue.push(static_cast<TypeParam>(3));
    EXPECT_FALSE(queue.IsEmpty());
    EXPECT_EQ(queue.pop_start(), static_cast<TypeParam>(1));
    EXPECT_EQ(queue.pop_start(), static_cast<TypeParam>(2));
    EXPECT_EQ(queue.pop_start(), static_cast<TypeParam>(3));
    EXPECT_TRUE(queue.IsEmpty());
}

TYPED_TEST(QueueTests, PopFromEmptyThrowsQueueEmpty) {
    Queue<TypeParam> queue;
    EXPECT_THROW(queue.pop_start(), QueueExceptions::QueueEmpty);
}

TYPED_TEST(QueueTests, PushConstAndRvalue) {
    Queue<TypeParam> queue;
    TypeParam const const_value = static_cast<TypeParam>(42);
    TypeParam rvalue = static_cast<TypeParam>(100);
    queue.push(const_value);
    queue.push(std::move(rvalue));
    EXPECT_EQ(queue.pop_start(), const_value);
    EXPECT_EQ(queue.pop_start(), static_cast<TypeParam>(100));
    EXPECT_TRUE(queue.IsEmpty());
}

// Example with a custom printable type
#include <string>

struct MyPrintable {
    int value;
};

std::ostream& operator<<(std::ostream& os, const MyPrintable& p) {
    os << "MyPrintable(" << p.value << ")";
    return os;
}

TEST(QueueBufferPrintableTest, OutputStreamOperator) {
    _queue_buffer<MyPrintable, 3> buffer;
    buffer.push({1});
    buffer.push({2});
    buffer.push({3});
    std::stringstream ss;
    ss << buffer;
    EXPECT_EQ(ss.str(), "[MyPrintable(1),MyPrintable(2),MyPrintable(3)]");
}

TEST(QueuePrintableTest, OutputStreamOperator) {
    Queue<MyPrintable, 2> queue;
    queue.push({1});
    queue.push({2});
    queue.push({3});
    std::stringstream ss;
    ss << queue;
    EXPECT_EQ(ss.str(), "^[MyPrintable(1),MyPrintable(2)]->[MyPrintable(3)]^");
}