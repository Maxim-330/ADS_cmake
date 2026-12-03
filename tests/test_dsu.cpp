// Copyright 2026 Onotin Maxim

#include <gtest/gtest.h>

#include "..//lib_dsu/dsu.h"
#include "..//lib_dsu/dsu.cpp"

TEST(DSUTest, Initialization) {
  DSU dsu(5);
  for (size_t i = 1; i <= 5; ++i) {
    EXPECT_EQ(dsu.find(i), i);
  }
}

TEST(DSUTest, UnionBasic) {
  DSU dsu(5);
  dsu.union_of_sets(1, 2);
  EXPECT_EQ(dsu.find(1), dsu.find(2));

  dsu.union_of_sets(3, 4);
  EXPECT_EQ(dsu.find(3), dsu.find(4));

  EXPECT_NE(dsu.find(1), dsu.find(3));
}

TEST(DSUTest, UnionChain) {
  DSU dsu(5);
  dsu.union_of_sets(1, 2);
  dsu.union_of_sets(2, 3);
  dsu.union_of_sets(3, 4);

  size_t root = dsu.find(1);
  EXPECT_EQ(dsu.find(2), root);
  EXPECT_EQ(dsu.find(3), root);
  EXPECT_EQ(dsu.find(4), root);
}

TEST(DSUTest, UnionDifferentSets) {
  DSU dsu(6);
  dsu.union_of_sets(1, 2);
  dsu.union_of_sets(3, 4);
  dsu.union_of_sets(5, 6);

  dsu.union_of_sets(1, 3);
  dsu.union_of_sets(3, 5);

  size_t root = dsu.find(1);
  for (size_t i = 2; i <= 6; ++i) {
    EXPECT_EQ(dsu.find(i), root);
  }
}

TEST(DSUTest, OutOfRange) {
  DSU dsu(3);
  EXPECT_THROW(dsu.find(0), std::out_of_range);
  EXPECT_THROW(dsu.find(4), std::out_of_range);
  EXPECT_THROW(dsu.union_of_sets(0, 1), std::out_of_range);
}
