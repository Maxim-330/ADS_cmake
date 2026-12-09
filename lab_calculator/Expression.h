// Copyright 2026 Maxim Onotin
// include/Expression.h
#ifndef LAB_CALCULATOR_INCLUDE_EXPRESSION_H_
#define LAB_CALCULATOR_INCLUDE_EXPRESSION_H_

#include <string>

#include "..//lab_calculator/Lexem.h"
#include "..//lib_dlist/d_list.h"

// Пара (имя переменной, значение)
struct VarValue {
  std::string name;
  double value;
  VarValue(const std::string& n, double v) : name(n), value(v) {}
};

class Expression {
 private:
  std::string source_;
  DLinkedList<Lexem> lexems_;
  DLinkedList<Lexem> rpn_;
  DLinkedList<VarValue> variables_;

  void BuildRPN();

 public:
  Expression() = default;

  void Create(const std::string& input);  // парсинг + ОПЗ (обратная запись)
  void SetVariable(const std::string& name, double v);
  bool HasVariable(const std::string& name) const;
  bool GetVariableValue(const std::string& name, double& out) const;

  double Evaluate() const;  // по ОПЗ
  DLinkedList<std::string> GetVariableNames() const;

  std::string GetSource() const { return source_; }
  bool IsEmpty() const { return source_.empty(); }
};

#endif  // LAB_CALCULATOR_INCLUDE_EXPRESSION_H_
