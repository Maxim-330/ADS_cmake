// tests/test_QS_on_list.cpp
// Copyright 2026 Maxim Onotin

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>
#include <string>

#include "lib_QS_on_list/queue_on_list.h"
#include "lib_QS_on_list/stack_on_list.h"

TEST(StackOnListTest, EmptyOnCreate) {
  StackOnList<int> s;
  EXPECT_TRUE(s.is_empty());
  EXPECT_EQ(s.size(), 0u);
}

TEST(StackOnListTest, PushIncreasesSize) {
  StackOnList<int> s;
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_FALSE(s.is_empty());
  EXPECT_EQ(s.size(), 3u);
}

TEST(StackOnListTest, PopReturnsLifo) {
  StackOnList<int> s;
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_EQ(s.pop(), 3);
  EXPECT_EQ(s.pop(), 2);
  EXPECT_EQ(s.pop(), 1);
  EXPECT_TRUE(s.is_empty());
}

TEST(StackOnListTest, TopReturnsLastPushed) {
  StackOnList<int> s;
  s.push(10);
  s.push(20);
  EXPECT_EQ(s.top(), 20);
  s.push(30);
  EXPECT_EQ(s.top(), 30);
  EXPECT_EQ(s.size(), 3u);
}

TEST(StackOnListTest, TopIsMutable) {
  StackOnList<int> s;
  s.push(5);
  s.top() = 42;
  EXPECT_EQ(s.top(), 42);
  EXPECT_EQ(s.pop(), 42);
}

TEST(StackOnListTest, PopOnEmptyThrows) {
  StackOnList<int> s;
  EXPECT_THROW(s.pop(), std::underflow_error);
}

TEST(StackOnListTest, TopOnEmptyThrows) {
  StackOnList<int> s;
  EXPECT_THROW(s.top(), std::underflow_error);
}

TEST(StackOnListTest, ConstTopWorks) {
  StackOnList<int> s;
  s.push(7);
  const StackOnList<int>& cs = s;
  EXPECT_EQ(cs.top(), 7);
}

TEST(StackOnListTest, CopyConstructor) {
  StackOnList<int> s;
  s.push(1);
  s.push(2);
  StackOnList<int> copy(s);
  EXPECT_EQ(copy.size(), 2u);
  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_EQ(s.size(), 2u);
}

TEST(StackOnListTest, WorksWithStrings) {
  StackOnList<std::string> s;
  s.push("a");
  s.push("b");
  EXPECT_EQ(s.top(), "b");
  EXPECT_EQ(s.pop(), "b");
  EXPECT_EQ(s.pop(), "a");
}

TEST(QueueOnListTest, EmptyOnCreate) {
  QueueOnList<int> q;
  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueOnListTest, PushIncreasesSize) {
  QueueOnList<int> q;
  q.push(1);
  q.push(2);
  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.size(), 2u);
}

TEST(QueueOnListTest, PopReturnsFifo) {
  QueueOnList<int> q;
  q.push(1);
  q.push(2);
  q.push(3);
  EXPECT_EQ(q.pop(), 1);
  EXPECT_EQ(q.pop(), 2);
  EXPECT_EQ(q.pop(), 3);
  EXPECT_TRUE(q.is_empty());
}

TEST(QueueOnListTest, FrontAndBack) {
  QueueOnList<int> q;
  q.push(10);
  q.push(20);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 20);
  q.push(30);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 30);
  EXPECT_EQ(q.size(), 3u);
}

TEST(QueueOnListTest, FrontIsMutable) {
  QueueOnList<int> q;
  q.push(5);
  q.front() = 42;
  EXPECT_EQ(q.front(), 42);
  EXPECT_EQ(q.pop(), 42);
}

TEST(QueueOnListTest, PopOnEmptyThrows) {
  QueueOnList<int> q;
  EXPECT_THROW(q.pop(), std::underflow_error);
}

TEST(QueueOnListTest, FrontOnEmptyThrows) {
  QueueOnList<int> q;
  EXPECT_THROW(q.front(), std::underflow_error);
}

TEST(QueueOnListTest, BackOnEmptyThrows) {
  QueueOnList<int> q;
  EXPECT_THROW(q.back(), std::underflow_error);
}

TEST(QueueOnListTest, ConstFrontWorks) {
  QueueOnList<int> q;
  q.push(7);
  const QueueOnList<int>& cq = q;
  EXPECT_EQ(cq.front(), 7);
}

TEST(QueueOnListTest, CopyConstructor) {
  QueueOnList<int> q;
  q.push(1);
  q.push(2);
  QueueOnList<int> copy(q);
  EXPECT_EQ(copy.size(), 2u);
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(q.size(), 2u);
}

TEST(QueueOnListTest, WorksWithStrings) {
  QueueOnList<std::string> q;
  q.push("a");
  q.push("b");
  EXPECT_EQ(q.front(), "a");
  EXPECT_EQ(q.pop(), "a");
  EXPECT_EQ(q.pop(), "b");
}
