// tests/test_list.cpp
// Copyright 2026 Maxim Onotin

#include <gtest/gtest.h>

#include "lib_list/list.h"

TEST(ListTest, EmptyList) {
  List<int> list;
  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(ListTest, PushBack) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  EXPECT_EQ(list.size(), 2);
  EXPECT_FALSE(list.is_empty());
}

TEST(ListTest, PushFront) {
  List<int> list;
  list.push_front(10);
  list.push_front(20);
  EXPECT_EQ(list.size(), 2);
}

TEST(ListTest, PopFront) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  EXPECT_EQ(list.pop_front(), 10);
  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.pop_front(), 20);
  EXPECT_TRUE(list.is_empty());
}

TEST(ListTest, PopBack) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  EXPECT_EQ(list.pop_back(), 20);
  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.pop_back(), 10);
  EXPECT_TRUE(list.is_empty());
}

TEST(ListTest, PopFromEmptyThrows) {
  List<int> list;
  EXPECT_THROW(list.pop_front(), std::underflow_error);
  EXPECT_THROW(list.pop_back(), std::underflow_error);
}

TEST(ListTest, InsertMiddle) {
  List<int> list;
  list.push_back(1);
  list.push_back(3);
  list.insert(1, 2);
  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.pop_front(), 1);
  EXPECT_EQ(list.pop_front(), 2);
  EXPECT_EQ(list.pop_front(), 3);
}

TEST(ListTest, EraseMiddle) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  EXPECT_EQ(list.erase(1), 2);
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.pop_front(), 1);
  EXPECT_EQ(list.pop_front(), 3);
}

TEST(ListTest, CopyConstructor) {
  List<int> list1;
  list1.push_back(1);
  list1.push_back(2);
  List<int> list2 = list1;
  EXPECT_EQ(list2.size(), 2);
  EXPECT_EQ(list2.pop_front(), 1);
  EXPECT_EQ(list2.pop_front(), 2);
  EXPECT_EQ(list1.size(), 2);
}

TEST(ListTest, AssignmentOperator) {
  List<int> list1;
  list1.push_back(1);
  List<int> list2;
  list2.push_back(2);
  list2 = list1;
  EXPECT_EQ(list2.size(), 1);
  EXPECT_EQ(list2.pop_front(), 1);
}

TEST(IteratorTest, BasicIteration) {
  List<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);
  int sum = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    sum += (*it);
  }
  EXPECT_EQ(sum, 60);
}

TEST(IteratorTest, ModifyElement) {
  List<int> list;
  list.push_back(10);
  auto it = list.begin();
  *it = 99;
  EXPECT_EQ(*it, 99);
  EXPECT_EQ(list.pop_front(), 99);
}

TEST(IteratorTest, PostAndPreIncrement) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  auto it = list.begin();
  EXPECT_EQ(*it, 1);
  auto it2 = it++;
  EXPECT_EQ(*it2, 1);
  EXPECT_EQ(*it, 2);
  it2 = ++it;
  EXPECT_EQ(it, list.end());
}

TEST(IteratorTest, PlusAndPlusEquals) {
  List<int> list;
  for (int i = 0; i < 5; ++i) list.push_back(i);
  auto it = list.begin();

  it += 2;
  EXPECT_EQ(*it, 2);

  auto it2 = it + 2;
  EXPECT_EQ(*it2, 4);

  EXPECT_THROW(it += 10, std::out_of_range);
}

TEST(IteratorTest, Comparison) {
  List<int> list;
  list.push_back(1);
  auto it1 = list.begin();
  auto it2 = list.begin();
  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 != it2);

  ++it1;
  EXPECT_FALSE(it1 == it2);
  EXPECT_TRUE(it1 != it2);
}
