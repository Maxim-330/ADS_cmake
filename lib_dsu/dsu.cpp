// Copyright 2026 Onotin Maxim

#include "..//lib_dsu/dsu.h"

#include <stdexcept>

DSU::DSU(size_t size)
    : _parent(new size_t[size]), _rank(new size_t[size]()), _size(size) {
  for (size_t i = 0; i < size; ++i) {
    _parent[i] = i;
  }
}

DSU::~DSU() {
  delete[] _parent;
  delete[] _rank;
}

size_t DSU::find(size_t element) {
  if (element == 0 || element > _size) {
    throw std::out_of_range("Element is out of range");
  }

  size_t real_element = element - 1;

  if (_parent[real_element] != real_element) {
    size_t root = find(_parent[real_element] + 1) - 1;
    _parent[real_element] = root;
  }

  return _parent[real_element] + 1;
}

void DSU::union_of_sets(size_t first, size_t second) {
  size_t root1 = find(first) - 1;
  size_t root2 = find(second) - 1;

  if (root1 == root2) {
    return;
  }

  if (_rank[root1] < _rank[root2]) {
    _parent[root1] = root2;
  } else if (_rank[root1] > _rank[root2]) {
    _parent[root2] = root1;
  } else {
    _parent[root2] = root1;
    _rank[root1]++;
  }
}
