// lib_QS_on_list/stack_on_list.h
// Copyright 2026 Maxim Onotin

#ifndef LIB_QS_ON_LIST_STACK_ON_LIST_H_
#define LIB_QS_ON_LIST_STACK_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "..//lib_list/list.h"

template <class T>
class StackOnList {
 private:
  List<T> _list;

 public:
  StackOnList() = default;
  StackOnList(const StackOnList& other) = default;
  StackOnList& operator=(const StackOnList& other) = default;
  ~StackOnList() = default;

  bool is_empty() const noexcept { return _list.is_empty(); }
  size_t size() const noexcept { return _list.size(); }

  void push(const T& value) { _list.push_front(value); }

  T pop() {
    if (is_empty()) throw std::underflow_error("Stack is empty");
    return _list.pop_front();
  }

  T& top() {
    if (is_empty()) throw std::underflow_error("Stack is empty");
    return *_list.begin();
  }

  const T& top() const {
    if (is_empty()) throw std::underflow_error("Stack is empty");
    return *_list.begin();
  }
};

#endif  // LIB_QS_ON_LIST_STACK_ON_LIST_H_
