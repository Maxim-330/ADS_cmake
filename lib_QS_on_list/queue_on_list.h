// lib_QS_on_list/queue_on_list.h
// Copyright 2026 Maxim Onotin

#ifndef LIB_QS_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QS_ON_LIST_QUEUE_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "..//lib_list/list.h"

template <class T>
class QueueOnList {
 private:
  List<T> _list;

 public:
  QueueOnList() = default;
  QueueOnList(const QueueOnList& other) = default;
  QueueOnList& operator=(const QueueOnList& other) = default;
  ~QueueOnList() = default;

  bool is_empty() const noexcept { return _list.is_empty(); }
  size_t size() const noexcept { return _list.size(); }

  void push(const T& value) { _list.push_back(value); }

  T pop() {
    if (is_empty()) throw std::underflow_error("Queue is empty");
    return _list.pop_front();
  }

  T& front() {
    if (is_empty()) throw std::underflow_error("Queue is empty");
    return *_list.begin();
  }

  const T& front() const {
    if (is_empty()) throw std::underflow_error("Queue is empty");
    return *_list.begin();
  }

  T& back() {
    if (is_empty()) throw std::underflow_error("Queue is empty");
    auto it = _list.begin();
    auto last = it;
    for (; it != _list.end(); ++it) {
      last = it;
    }
    return *last;
  }
};

#endif  // LIB_QS_ON_LIST_QUEUE_ON_LIST_H_
