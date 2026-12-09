// Copyright 2026 Maxim Onotin
#ifndef LAB_CALCULATOR_INCLUDE_LEXEM_H_
#define LAB_CALCULATOR_INCLUDE_LEXEM_H_

#include <cfloat>
#include <string>

enum TypeLexem {
  Constant,
  Variable,
  OpenBracket,
  ClosedBracket,
  Function,
  Operator,
  UnOperator
};

struct Lexem {
  std::string name;
  TypeLexem type;
  double value;
  int priority;
  double (*function)(double);

  Lexem()
      : name(""), type(Constant), value(0.0), priority(-1), function(nullptr) {}

  Lexem(std::string _name, TypeLexem _type, double _value = DBL_MAX,
        int _priority = -1, double (*_function)(double) = nullptr)
      : name(_name),
        type(_type),
        value(_value),
        priority(_priority),
        function(_function) {}
};

#endif  // LAB_CALCULATOR_INCLUDE_LEXEM_H_
