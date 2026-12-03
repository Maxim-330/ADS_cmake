// Copyright 2026 Onotin Maxim

#ifndef LIB_DSU_DSU_H_
#define LIB_DSU_DSU_H_

#include <cstddef>

class DSU {
 public:
  explicit DSU(size_t size = 1);
  ~DSU();

  size_t find(size_t element);
  void union_of_sets(size_t first, size_t second);

 private:
  size_t* _parent;
  size_t* _rank;
  size_t _size;
};

#endif  // LIB_DSU_DSU_H_
