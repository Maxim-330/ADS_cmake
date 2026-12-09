// tests/test_d_list.cpp
// Copyright 2026 Maxim Onotin

#include <gtest/gtest.h>

#include "lib_dlist/d_list.h"

TEST(DListTest, EmptyList) {
  DLinkedList<int> list;
  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(DListTest, PushBackAndFront) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_front(5);

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.pop_front(), 5);
  EXPECT_EQ(list.pop_front(), 10);
  EXPECT_EQ(list.pop_front(), 20);
}

TEST(DListTest, PopBackAndFront) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  EXPECT_EQ(list.pop_back(), 30);
  EXPECT_EQ(list.pop_front(), 10);
  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.pop_back(), 20);
  EXPECT_TRUE(list.is_empty());
}

TEST(DListTest, PopFromEmptyThrows) {
  DLinkedList<int> list;
  EXPECT_THROW(list.pop_front(), std::underflow_error);
  EXPECT_THROW(list.pop_back(), std::underflow_error);
}

TEST(DListTest, InsertMiddle) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(3);
  list.insert(1, 2);

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.pop_front(), 1);
  EXPECT_EQ(list.pop_front(), 2);
  EXPECT_EQ(list.pop_front(), 3);
}

TEST(DListTest, EraseMiddle) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  EXPECT_EQ(list.erase(1), 2);
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.pop_front(), 1);
  EXPECT_EQ(list.pop_front(), 3);
}

TEST(DListTest, CopyAndAssignment) {
  DLinkedList<int> list1;
  list1.push_back(1);
  list1.push_back(2);

  DLinkedList<int> list2 = list1;
  EXPECT_EQ(list2.size(), 2);
  EXPECT_EQ(list2.pop_front(), 1);
  EXPECT_EQ(list2.pop_front(), 2);

  DLinkedList<int> list3;
  list3.push_back(99);
  list3 = list1;
  EXPECT_EQ(list3.size(), 2);
  EXPECT_EQ(list3.pop_front(), 1);
}

TEST(DListIteratorTest, ForwardIteration) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  int sum = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 60);
}

TEST(DListIteratorTest, BackwardIteration) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  auto it = list.begin();
  ++it;
  ++it;

  EXPECT_EQ(*it, 30);

  it--;
  EXPECT_EQ(*it, 20);

  it--;
  EXPECT_EQ(*it, 10);
}

// TEST(DListIteratorTest, ModifyElement) {
//  DLinkedList<int> list;
//  list.push_back(10);
//  list.push_back(20);
//
//  auto it = list.begin();
//  *it = 99;
//  EXPECT_EQ(*it, 99);
//
//  ++it;
//  *it = 88;
//  EXPECT_EQ(list.pop_front(), 99);
//  EXPECT_EQ(list.pop_front(), 88);
//}

TEST(DListIteratorTest, PostAndPreIncrement) {
  DLinkedList<int> list;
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

TEST(DListIteratorTest, PostAndPreDecrement) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  auto it = list.begin();
  ++it;
  ++it;
  EXPECT_EQ(*it, 3);
  auto it2 = it--;
  EXPECT_EQ(*it2, 3);
  EXPECT_EQ(*it, 2);
  it2 = --it;
  EXPECT_EQ(*it2, 1);
  EXPECT_EQ(it, list.begin());
}

TEST(DListIteratorTest, PlusAndPlusEquals) {
  DLinkedList<int> list;
  for (int i = 0; i < 5; ++i) list.push_back(i);

  auto it = list.begin();
  it += 2;
  EXPECT_EQ(*it, 2);

  auto it2 = it + 2;
  EXPECT_EQ(*it2, 4);

  EXPECT_THROW(it += 10, std::out_of_range);
}

TEST(DListIteratorTest, MinusAndMinusEquals) {
  DLinkedList<int> list;
  for (int i = 0; i < 5; ++i) list.push_back(i);

  auto it = list.begin();
  it += 4;
  EXPECT_EQ(*it, 4);

  it -= 2;
  EXPECT_EQ(*it, 2);

  auto it2 = it - 1;
  EXPECT_EQ(*it2, 1);

  EXPECT_THROW(it -= 10, std::out_of_range);
}

TEST(DListIteratorTest, Comparison) {
  DLinkedList<int> list;
  list.push_back(1);

  auto it1 = list.begin();
  auto it2 = list.begin();

  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 != it2);

  ++it1;
  EXPECT_FALSE(it1 == it2);
  EXPECT_TRUE(it1 != it2);
}
