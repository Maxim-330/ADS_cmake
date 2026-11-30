// tests/test_MultiStack.cpp
// Copyright 2026 Maxim Onotin

#include <gtest/gtest.h>

#include <utility>

#include "lib_MultiStack/MultiStack.h"

TEST(MultiStackTest, Constructor) {
  MultiStack<int> ms(3, 5);
  EXPECT_EQ(ms.size(0), 0);
  EXPECT_EQ(ms.size(1), 0);
  EXPECT_EQ(ms.size(2), 0);
  EXPECT_TRUE(ms.is_empty(0));
  EXPECT_TRUE(ms.is_empty(1));
  EXPECT_TRUE(ms.is_empty(2));
  EXPECT_FALSE(ms.is_full(0));
  EXPECT_FALSE(ms.is_overflow());
}

TEST(MultiStackTest, PushPopTop) {
  MultiStack<int> ms(2, 3);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 1);

  EXPECT_EQ(ms.top(0), 2);
  EXPECT_EQ(ms.top(1), 3);
  EXPECT_EQ(ms.size(0), 2);
  EXPECT_EQ(ms.size(1), 1);
  EXPECT_FALSE(ms.is_empty(0));
  EXPECT_FALSE(ms.is_empty(1));

  EXPECT_EQ(ms.pop(0), 2);
  EXPECT_EQ(ms.pop(0), 1);
  EXPECT_TRUE(ms.is_empty(0));
  EXPECT_EQ(ms.pop(1), 3);
  EXPECT_TRUE(ms.is_empty(1));
}

TEST(MultiStackTest, Overflow) {
  MultiStack<int> ms(2, 2);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 1);
  ms.push(4, 1);
  EXPECT_TRUE(ms.is_overflow());
  EXPECT_THROW(ms.push(5, 0), std::overflow_error);
  EXPECT_THROW(ms.push(6, 1), std::overflow_error);
}

TEST(MultiStackTest, Repack) {
  MultiStack<int> ms(2, 2);
  ms.push(1, 0);
  ms.push(2, 0);
  EXPECT_TRUE(ms.is_full(0));
  EXPECT_FALSE(ms.is_full(1));

  ms.push(3, 0);
  EXPECT_EQ(ms.size(0), 3);
  EXPECT_EQ(ms.top(0), 3);
  EXPECT_EQ(ms.pop(0), 3);
  EXPECT_EQ(ms.pop(0), 2);
  EXPECT_EQ(ms.pop(0), 1);
  EXPECT_TRUE(ms.is_empty(0));
}

TEST(MultiStackTest, Copy) {
  MultiStack<int> ms1(2, 3);
  ms1.push(1, 0);
  ms1.push(2, 1);
  MultiStack<int> ms2(ms1);
  EXPECT_EQ(ms2.top(0), 1);
  EXPECT_EQ(ms2.top(1), 2);
  ms2.push(3, 0);
  EXPECT_EQ(ms2.top(0), 3);
  EXPECT_EQ(ms1.size(0), 1);
  EXPECT_EQ(ms2.size(0), 2);
}

TEST(MultiStackTest, Move) {
  MultiStack<int> ms1(2, 3);
  ms1.push(1, 0);
  MultiStack<int> ms2(std::move(ms1));

  EXPECT_EQ(ms2.top(0), 1);
  EXPECT_EQ(ms2.size(0), 1);
}

TEST(MultiStackTest, Assignment) {
  MultiStack<int> ms1(2, 3);
  ms1.push(1, 0);
  MultiStack<int> ms2(2, 3);
  ms2 = ms1;
  EXPECT_EQ(ms2.top(0), 1);
  ms2.push(2, 0);
  EXPECT_EQ(ms2.top(0), 2);
  EXPECT_EQ(ms1.size(0), 1);

  MultiStack<int> ms3(2, 3);
  ms3 = std::move(ms1);
  EXPECT_EQ(ms3.top(0), 1);
  EXPECT_EQ(ms3.size(0), 1);
}

TEST(MultiStackTest, InvalidIndex) {
  MultiStack<int> ms(2, 3);
  EXPECT_THROW(ms.push(1, 2), std::invalid_argument);
  EXPECT_THROW(ms.pop(2), std::invalid_argument);
  EXPECT_THROW(ms.top(2), std::invalid_argument);
  EXPECT_THROW(ms.size(2), std::invalid_argument);
  EXPECT_THROW(ms.is_empty(2), std::invalid_argument);
  EXPECT_THROW(ms.is_full(2), std::invalid_argument);
}

TEST(MultiStackTest, EmptyPop) {
  MultiStack<int> ms(2, 3);
  EXPECT_THROW(ms.pop(0), std::underflow_error);
  EXPECT_THROW(ms.top(0), std::underflow_error);
}

TEST(MultiStackTest, RepackMultipleStacks) {
  MultiStack<int> ms(3, 2);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 1);
  ms.push(4, 2);
  ms.push(5, 2);
  ms.push(6, 2);
  EXPECT_EQ(ms.size(0), 2);
  EXPECT_EQ(ms.size(1), 1);
  EXPECT_EQ(ms.size(2), 3);
  EXPECT_EQ(ms.top(0), 2);
  EXPECT_EQ(ms.top(1), 3);
  EXPECT_EQ(ms.top(2), 6);
}
