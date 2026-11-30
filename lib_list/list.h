// lib_list/list.h
// Copyright 2026 Maxim Onotin

#ifndef LIB_LIST_LIST_H_
#define LIB_LIST_LIST_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class List {
 private:
  struct Node {
    T data;
    Node* next;

    explicit Node(const T& val, Node* nxt = nullptr) : data(val), next(nxt) {}
  };

  Node* _head;
  Node* _tail;
  size_t _size;

 public:
  template <typename Type>
  class Iterator {
   private:
    Type* _cur;

   public:
    explicit Iterator(Type* cur = nullptr) : _cur(cur) {}

    auto& operator*() const { return _cur->data; }
    auto operator->() const { return &_cur->data; }

    Iterator& operator=(const Iterator& other) {
      if (this != &other) {
        _cur = other._cur;
      }
      return *this;
    }

    bool operator==(const Iterator& other) const { return _cur == other._cur; }
    bool operator!=(const Iterator& other) const { return _cur != other._cur; }

    Iterator& operator++() {
      if (_cur) _cur = _cur->next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator temp = *this;
      ++(*this);
      return temp;
    }

    Iterator& operator+=(int n) {
      while (n > 0) {
        if (!_cur) throw std::out_of_range("Out of range");
        _cur = _cur->next;
        --n;
      }
      return *this;
    }

    Iterator operator+(int n) const {
      Iterator temp = *this;
      temp += n;
      return temp;
    }
  };

  typedef Iterator<Node> iterator;
  typedef Iterator<const Node> const_iterator;

  iterator begin() { return iterator(_head); }
  iterator end() { return iterator(nullptr); }
  const_iterator begin() const { return const_iterator(_head); }
  const_iterator end() const { return const_iterator(nullptr); }

  List() : _head(nullptr), _tail(nullptr), _size(0) {}

  List(const List& other) : _head(nullptr), _tail(nullptr), _size(0) {
    Node* curr = other._head;
    while (curr) {
      push_back(curr->data);
      curr = curr->next;
    }
  }

  ~List() { clear(); }

  List& operator=(const List& other) {
    if (this != &other) {
      clear();
      Node* curr = other._head;
      while (curr) {
        push_back(curr->data);
        curr = curr->next;
      }
    }
    return *this;
  }

  void push_back(const T& val) {
    Node* new_node = new Node(val);
    if (!_head) {
      _head = new_node;
      _tail = new_node;
    } else {
      _tail->next = new_node;
      _tail = new_node;
    }
    _size++;
  }

  void push_front(const T& val) {
    Node* new_node = new Node(val, _head);
    if (!_head) _tail = new_node;
    _head = new_node;
    _size++;
  }

  void insert(size_t index, const T& val) {
    if (index > _size) throw std::out_of_range("Index out of range");
    if (index == 0) {
      push_front(val);
      return;
    }
    if (index == _size) {
      push_back(val);
      return;
    }

    Node* curr = _head;
    for (size_t i = 0; i < index - 1; ++i) {
      curr = curr->next;
    }
    Node* new_node = new Node(val, curr->next);
    curr->next = new_node;
    _size++;
  }

  T pop_front() {
    if (!_head) throw std::underflow_error("Empty list");
    Node* temp = _head;
    T val = temp->data;
    _head = _head->next;
    if (!_head) _tail = nullptr;
    delete temp;
    _size--;
    return val;
  }

  T pop_back() {
    if (!_head) throw std::underflow_error("Empty list");
    T val = _tail->data;
    if (_head == _tail) {
      delete _head;
      _head = nullptr;
      _tail = nullptr;
    } else {
      Node* curr = _head;
      while (curr->next != _tail) curr = curr->next;
      delete _tail;
      _tail = curr;
      _tail->next = nullptr;
    }
    _size--;
    return val;
  }

  T erase(size_t index) {
    if (index >= _size) throw std::out_of_range("Index out of range");
    if (index == 0) return pop_front();
    if (index == _size - 1) return pop_back();

    Node* curr = _head;
    for (size_t i = 0; i < index - 1; ++i) {
      curr = curr->next;
    }
    Node* to_delete = curr->next;
    T val = to_delete->data;
    curr->next = to_delete->next;
    delete to_delete;
    _size--;
    return val;
  }

  size_t size() const { return _size; }
  bool is_empty() const { return _size == 0; }

  void clear() {
    Node* curr = _head;
    while (curr) {
      Node* next = curr->next;
      delete curr;
      curr = next;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
  }
};

#endif  // LIB_LIST_LIST_H_
