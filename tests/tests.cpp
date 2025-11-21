#include <gtest/gtest.h>
#include "queue.h"
#include "custom_memory_resource.h"
#include "complex_type.h"
#include <stdexcept>
#include <vector>
#include <numeric>

TEST(QueueTest, IntPushPop) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);

    q.push(1);
    q.push(2);
    q.push(3);

    EXPECT_EQ(q.front(), 1);
    q.pop();
    EXPECT_EQ(q.front(), 2);
    q.pop();
    EXPECT_EQ(q.front(), 3);
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, ComplexType) {
    CustomMemoryResource mr;
    Queue<ComplexType> q(&mr);

    ComplexType t1{1, "Test", 5.5};
    q.push(t1);

    EXPECT_EQ(q.front().name, "Test");
    EXPECT_EQ(q.front(), t1);
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, Iterator) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);
    q.push(100);
    q.push(200);

    auto it = q.begin();
    EXPECT_EQ(*it, 100);
    ++it;
    EXPECT_EQ(*it, 200);
    ++it;
    EXPECT_EQ(it, q.end());
}

TEST(MemoryResourceTest, ReuseMemory) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);

    q.push(10);
    int expected_value = q.front();
    q.pop();

    q.push(20);

    EXPECT_EQ(q.front(), 20);
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, EmptyQueuePopThrows) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);
    EXPECT_TRUE(q.empty());

    EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(QueueTest, EmptyQueueFrontThrows) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);
    EXPECT_TRUE(q.empty());

    EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(QueueTest, OneElementQueue) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);

    q.push(99);

    EXPECT_FALSE(q.empty());
    EXPECT_EQ(q.front(), 99);
    q.pop();

    EXPECT_TRUE(q.empty());
    EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(QueueTest, IteratorPostIncrement) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);
    q.push(5);
    q.push(6);

    auto it1 = q.begin();

    auto it_old = it1++;

    EXPECT_EQ(*it_old, 5);
    EXPECT_EQ(*it1, 6);
}

TEST(QueueTest, IteratorAfterPop) {
    CustomMemoryResource mr;
    Queue<int> q(&mr);
    q.push(1);
    q.push(2);
    q.push(3);

    q.pop();

    std::vector<int> result;
    for (int val : q) {
        result.push_back(val);
    }
    EXPECT_EQ(result, std::vector<int>({2, 3}));
}

TEST(QueueTest, StressTestComplexType) {
    CustomMemoryResource mr;
    Queue<ComplexType> q(&mr);

    std::vector<ComplexType> data = {
            {10, "A", 0.1}, {20, "B", 0.2}, {30, "C", 0.3}, {40, "D", 0.4}
    };

    for (const auto& item : data) {
        q.push(item);
    }

    EXPECT_EQ(q.front().id, 10);
    q.pop();

    q.push({50, "E", 0.5});

    EXPECT_EQ(q.front().id, 20);
    q.pop();
    q.pop();
    q.pop();

    EXPECT_EQ(q.front().id, 50);
    q.pop();

    EXPECT_TRUE(q.empty());
}