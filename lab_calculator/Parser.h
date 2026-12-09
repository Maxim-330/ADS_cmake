// Copyright 2026 Maxim Onotin
// include/Parser.h
#ifndef LAB_CALCULATOR_INCLUDE_PARSER_H_
#define LAB_CALCULATOR_INCLUDE_PARSER_H_

#include <string>

#include "..//lab_calculator/Lexem.h"
#include "..//lib_dlist/d_list.h"

class Parser {
 public:
  // Разбивает строку на лексемы. Бросает std::runtime_error при ошибке.
  static DLinkedList<Lexem> Parse(const std::string& input);
};

#endif  // LAB_CALCULATOR_INCLUDE_PARSER_H_
