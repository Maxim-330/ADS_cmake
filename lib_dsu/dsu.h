// Copyright 2026 Onotin Maxim

#ifndef INCLUDE_DSU_H_
#define INCLUDE_DSU_H_

#include <cstddef>

class DSU {
  size_t* _parent;
  size_t* _rank;
  size_t _size;

 public:
  DSU(size_t size = 1);
  ~DSU();

  size_t find(size_t element);
  void union_of_sets(size_t first, size_t second);

};

#endif  // INCLUDE_DSU_H_
