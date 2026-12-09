// Copyright 2026 Maxim Onotin
// include/Parser.h
#ifndef INCLUDE_PARSER_H_
#define INCLUDE_PARSER_H_

#include <string>

#include "Lexem.h"
#include "d_list.h"

class Parser {
 public:
  // Разбивает строку на лексемы. Бросает std::runtime_error при ошибке.
  static DLinkedList<Lexem> Parse(const std::string& input);
};

#endif  // INCLUDE_PARSER_H_
