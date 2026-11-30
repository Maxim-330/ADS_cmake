// Copyright 2026 Maxim Onotin
#pragma once

#include <algorithm>
#include <stdexcept>
#include <utility>

template <typename T>
class MultiStack {
 public:
  static const size_t DEF_STACK_SIZE = 5;

  explicit MultiStack(size_t N = 1, size_t one_stack_size = DEF_STACK_SIZE);
  MultiStack(const MultiStack& other);
  MultiStack(MultiStack&& other) noexcept;
  ~MultiStack();

  MultiStack<T>& operator=(const MultiStack<T>& other);
  MultiStack<T>& operator=(MultiStack<T>&& other) noexcept;

  void push(const T& elem, size_t index_of_stack);
  T pop(size_t index_of_stack);

  inline T& top(size_t index_of_stack) const;
  inline size_t size(size_t index_of_stack) const;
  inline bool is_empty(size_t index_of_stack) const;
  inline bool is_full(size_t index_of_stack) const;
  bool is_overflow() const noexcept;

 private:
  void repack(size_t call_stack_index);

  T* _data;
  size_t _N;
  size_t _full_size;
  size_t* _ls;
  size_t* _rs;
  size_t* _tops;
};

template <typename T>
MultiStack<T>::MultiStack(size_t N, size_t one_stack_size) {
  if (N == 0 || one_stack_size == 0) {
    throw std::invalid_argument("Bad args");
  }
  _N = N;
  _full_size = one_stack_size * _N;

  _data = new T[_full_size];
  _ls = new size_t[_N];
  _rs = new size_t[_N];
  _tops = new size_t[_N];

  for (size_t i = 0; i < _N; i++) {
    _ls[i] = i * one_stack_size;
    _rs[i] = (i + 1) * one_stack_size - 1;
    _tops[i] = _ls[i] - 1;
  }
}

template <typename T>
MultiStack<T>::MultiStack(const MultiStack& other) {
  _N = other._N;
  _full_size = other._full_size;
  _data = new T[_full_size];
  _ls = new size_t[_N];
  _rs = new size_t[_N];
  _tops = new size_t[_N];

  for (size_t i = 0; i < _full_size; i++) {
    _data[i] = other._data[i];
  }
  for (size_t i = 0; i < _N; i++) {
    _ls[i] = other._ls[i];
    _rs[i] = other._rs[i];
    _tops[i] = other._tops[i];
  }
}

template <typename T>
MultiStack<T>::MultiStack(MultiStack&& other) noexcept {
  _N = other._N;
  _full_size = other._full_size;
  _data = other._data;
  _ls = other._ls;
  _rs = other._rs;
  _tops = other._tops;

  other._data = nullptr;
  other._ls = other._rs = other._tops = nullptr;
  other._N = other._full_size = 0;
}

template <typename T>
MultiStack<T>::~MultiStack() {
  delete[] _data;
  delete[] _ls;
  delete[] _rs;
  delete[] _tops;
}

template <typename T>
MultiStack<T>& MultiStack<T>::operator=(const MultiStack<T>& other) {
  if (this == &other) {
    return *this;
  }
  MultiStack tmp(other);
  std::swap(_N, tmp._N);
  std::swap(_full_size, tmp._full_size);
  std::swap(_data, tmp._data);
  std::swap(_ls, tmp._ls);
  std::swap(_rs, tmp._rs);
  std::swap(_tops, tmp._tops);
  return *this;
}

template <typename T>
MultiStack<T>& MultiStack<T>::operator=(MultiStack<T>&& other) noexcept {
  if (this == &other) {
    return *this;
  }
  delete[] _data;
  delete[] _ls;
  delete[] _rs;
  delete[] _tops;

  _N = other._N;
  _full_size = other._full_size;
  _data = other._data;
  _ls = other._ls;
  _rs = other._rs;
  _tops = other._tops;

  other._data = nullptr;
  other._ls = other._rs = other._tops = nullptr;
  other._N = other._full_size = 0;
  return *this;
}

template <typename T>
void MultiStack<T>::push(const T& elem, size_t index_of_stack) {
  if (index_of_stack >= _N) {
    throw std::invalid_argument("Bad index");
  }
  if (is_overflow()) {
    throw std::overflow_error("All full");
  }

  if (is_full(index_of_stack)) {
    repack(index_of_stack);
  }

  _tops[index_of_stack]++;
  _data[_tops[index_of_stack]] = elem;
}

template <typename T>
T MultiStack<T>::pop(size_t index_of_stack) {
  if (index_of_stack >= _N) {
    throw std::invalid_argument("Bad index");
  }
  if (is_empty(index_of_stack)) {
    throw std::underflow_error("Empty");
  }

  _tops[index_of_stack]--;
  return _data[_tops[index_of_stack] + 1];
}

template <typename T>
inline T& MultiStack<T>::top(size_t index_of_stack) const {
  if (index_of_stack >= _N) {
    throw std::invalid_argument("Bad index");
  }
  if (is_empty(index_of_stack)) {
    throw std::underflow_error("Empty");
  }
  return _data[_tops[index_of_stack]];
}

template <typename T>
inline size_t MultiStack<T>::size(size_t index_of_stack) const {
  if (index_of_stack >= _N) {
    throw std::invalid_argument("Bad index");
  }
  return _tops[index_of_stack] - _ls[index_of_stack] + 1;
}

template <typename T>
inline bool MultiStack<T>::is_empty(size_t index_of_stack) const {
  if (index_of_stack >= _N) {
    throw std::invalid_argument("Bad index");
  }
  return _tops[index_of_stack] == _ls[index_of_stack] - 1;
}

template <typename T>
inline bool MultiStack<T>::is_full(size_t index_of_stack) const {
  if (index_of_stack >= _N) {
    throw std::invalid_argument("Bad index");
  }
  return _tops[index_of_stack] == _rs[index_of_stack];
}

template <typename T>
bool MultiStack<T>::is_overflow() const noexcept {
  for (size_t i = 0; i < _N; i++) {
    if (!is_full(i)) {
      return false;
    }
  }
  return true;
}

template <typename T>
void MultiStack<T>::repack(size_t call_stack_index) {
  size_t* need = new size_t[_N];
  for (size_t i = 0; i < _N; i++) {
    need[i] = size(i) + (i == call_stack_index ? 1 : 0);
  }

  T* new_data = new T[_full_size];
  size_t* new_ls = new size_t[_N];
  size_t* new_rs = new size_t[_N];
  size_t* new_tops = new size_t[_N];

  size_t pos = 0;

  for (size_t i = 0; i < _N; i++) {
    size_t take = need[i];
    if (pos + take > _full_size) {
      take = _full_size - pos;
    }

    new_ls[i] = pos;
    new_rs[i] = pos + take - 1;

    size_t old_count = size(i);
    for (size_t j = 0; j < old_count && j < take; j++) {
      new_data[pos + j] = std::move(_data[_ls[i] + j]);
    }
    new_tops[i] = new_ls[i] + std::min(old_count, take) - 1;

    pos += take;
  }

  if (pos < _full_size) {
    new_rs[_N - 1] = _full_size - 1;
  }

  delete[] _data;
  delete[] _ls;
  delete[] _rs;
  delete[] _tops;
  delete[] need;

  _data = new_data;
  _ls = new_ls;
  _rs = new_rs;
  _tops = new_tops;
}
