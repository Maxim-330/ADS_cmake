// Copyright 2026 Maxim Onotin
// src/Expression.cpp
#include "..//lab_calculator/Expression.h"

#include <cmath>
#include <stdexcept>
#include <string>

#include "..//lab_calculator/Parser.h"
#include "..//lib_stack_on_mass/Stack.h"

// Стек с запасом: фиксированный размер, как у StackOnMass который реализован
// ранее
static const size_t kStackCapacity = 100000;

// Создает выражение: парсит строку и строит ОПЗ
void Expression::Create(const std::string& input) {
  source_ = input;
  lexems_ = Parser::Parse(input);  // бросает исключение при ошибке
  if (lexems_.is_empty()) {
    throw std::runtime_error("Expression is empty");
  }
  rpn_.clear();
  BuildRPN();
}

// Строит ОПЗ из лексем
void Expression::BuildRPN() {
  StackOnMass<Lexem> st(kStackCapacity);

  Lexem prev;  // Храним предыдущую лексему
  bool is_first = true;
  int i = 0;

  for (auto it = lexems_.begin(); it != lexems_.end(); ++it, ++i) {
    Lexem cur = *it;

    // Константа / переменная — сразу в выход
    if (cur.type == Constant || cur.type == Variable) {
      rpn_.push_back(cur);
      prev = cur;
      is_first = false;
      continue;
    }

    // Функция — в стек
    if (cur.type == Function) {
      st.push(cur);
      prev = cur;
      is_first = false;
      continue;
    }

    // Открывающая скобка — в стек
    if (cur.type == OpenBracket) {
      st.push(cur);
      prev = cur;
      is_first = false;
      continue;
    }

    // Закрывающая скобка — выталкиваю до открывающей
    if (cur.type == ClosedBracket) {
      bool found = false;
      while (!st.is_empty()) {
        Lexem top = st.pop();
        if (top.type == OpenBracket) {
          found = true;
          break;
        }
        rpn_.push_back(top);
      }
      if (!found) {
        throw std::runtime_error("Mismatched parentheses: extra ')'");
      }
      // Если на вершине функция — выталкиваю
      if (!st.is_empty() && st.top().type == Function) {
        rpn_.push_back(st.pop());
      }
      prev = cur;
      is_first = false;
      continue;
    }

    // Оператор
    if (cur.type == Operator) {
      Lexem op = cur;

      // Проверка на унарный минус
      bool is_unary = false;
      if (cur.name == "-") {
        if (is_first) {
          is_unary = true;
        } else {
          if (prev.type == Operator || prev.type == UnOperator ||
              prev.type == Function || prev.type == OpenBracket) {
            is_unary = true;
          }
        }
      }

      if (is_unary) {
        op.type = UnOperator;
        op.priority = 3;  // унарный минус
      }

      while (!st.is_empty()) {
        Lexem top = st.top();
        if (top.type == OpenBracket) break;
        if (top.type == Function) {
          rpn_.push_back(st.pop());
          continue;
        }
        if (top.type == Operator || top.type == UnOperator) {
          bool need_pop;
          if (op.name == "^") {
            need_pop = top.priority > op.priority;  // ^ правая ассоциативность
          } else {
            need_pop = top.priority >= op.priority;
          }
          if (need_pop) {
            rpn_.push_back(st.pop());
          } else {
            break;
          }
        } else {
          break;
        }
      }
      st.push(op);
      prev = op;
      is_first = false;
      continue;
    }
  }

  // Выталкиваю остаток
  while (!st.is_empty()) {
    Lexem top = st.pop();
    if (top.type == OpenBracket) {
      throw std::runtime_error("Mismatched parentheses: extra '('");
    }
    rpn_.push_back(top);
  }

  // Проверка корректности по ОПЗ
  int depth = 0;
  for (auto it = rpn_.begin(); it != rpn_.end(); ++it) {
    const Lexem& l = *it;
    if (l.type == Constant || l.type == Variable) {
      ++depth;
    } else if (l.type == Operator) {
      if (depth < 2) {
        throw std::runtime_error("Syntax error: not enough operands for '" +
                                 l.name + "'");
      }
      --depth;
    } else if (l.type == UnOperator || l.type == Function) {
      if (depth < 1) {
        throw std::runtime_error("Syntax error: not enough operands for '" +
                                 l.name + "'");
      }
    }
  }
  if (depth != 1) {
    throw std::runtime_error(
        "Syntax error: invalid expression (operands/operators mismatch)");
  }
}

// Задает значение переменной (или добавляет новую)
void Expression::SetVariable(const std::string& name, double value) {
  for (auto it = variables_.begin(); it != variables_.end(); ++it) {
    if (it->name == name) {
      it->value = value;
      return;
    }
  }
  variables_.push_back(VarValue(name, value));
}

// Проверяет, есть ли переменная с таким именем
bool Expression::HasVariable(const std::string& name) const {
  for (auto it = variables_.begin(); it != variables_.end(); ++it) {
    if (it->name == name) return true;
  }
  return false;
}

// Получает значение переменной по имени (true если найдена)
bool Expression::GetVariableValue(const std::string& name, double& out) const {
  for (auto it = variables_.begin(); it != variables_.end(); ++it) {
    if (it->name == name) {
      out = it->value;
      return true;
    }
  }
  return false;
}

// Возвращает список уникальных имен переменных в выражении
DLinkedList<std::string> Expression::GetVariableNames() const {
  DLinkedList<std::string> names;
  for (auto it = lexems_.begin(); it != lexems_.end(); ++it) {
    if (it->type != Variable) continue;
    bool already = false;
    for (auto jt = names.begin(); jt != names.end(); ++jt) {
      if (*jt == it->name) {
        already = true;
        break;
      }
    }
    if (!already) names.push_back(it->name);
  }
  return names;
}

// Вычисляет значение выражения по ОПЗ с помощью стека
double Expression::Evaluate() const {
  if (rpn_.is_empty()) {
    throw std::runtime_error("Expression is not created");
  }

  StackOnMass<double> st(kStackCapacity);

  for (auto it = rpn_.begin(); it != rpn_.end(); ++it) {
    const Lexem& l = *it;

    if (l.type == Constant) {
      st.push(l.value);
    } else if (l.type == Variable) {
      double v = 0.0;
      if (!GetVariableValue(l.name, v)) {
        throw std::runtime_error("Variable '" + l.name + "' is not set");
      }
      st.push(v);
    } else if (l.type == UnOperator) {
      double a = st.pop();
      st.push(-a);
    } else if (l.type == Function) {
      double a = st.pop();
      st.push(l.function(a));
    } else if (l.type == Operator) {
      double b = st.pop();
      double a = st.pop();
      double res = 0.0;
      if (l.name == "+") {
        res = a + b;
      } else if (l.name == "-") {
        res = a - b;
      } else if (l.name == "*") {
        res = a * b;
      } else if (l.name == "/") {
        if (b == 0.0) throw std::runtime_error("Division by zero");
        res = a / b;
      } else if (l.name == "^") {
        res = std::pow(a, b);
      } else {
        throw std::runtime_error("Unknown operator: " + l.name);
      }
      st.push(res);
    }
  }

  // Вытаскиваем результат
  double result = st.pop();

  // Проверяем, что в стеке больше ничего не осталось
  if (!st.is_empty()) {
    throw std::runtime_error("Evaluation error: stack has more than one value");
  }

  return result;
}
