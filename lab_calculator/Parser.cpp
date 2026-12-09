// Copyright 2026 Maxim Onotin
// src/Parser.cpp
#include "..//lab_calculator/Parser.h"

#include <cctype>
#include <stdexcept>
#include <string>

#include "..//lab_calculator/MathFunctions.h"

static void ThrowError(const std::string& input, int pos,
                       const std::string& msg) {
  std::string s = "Input expression: " + input + "\n";
  s += "                 ";
  for (int i = 0; i < pos; ++i) s += " ";
  s += "^\n";
  s += "Error in function 'Parser::Parse()' at " + std::to_string(pos) +
       " symbol: " + msg;
  throw std::runtime_error(s);
}

static bool IsKnownFunction(const std::string& name, double (**fn)(double)) {
  if (name == "sin") {
    *fn = my_sin;
    return true;
  }
  if (name == "cos") {
    *fn = my_cos;
    return true;
  }
  if (name == "tg") {
    *fn = my_tg;
    return true;
  }
  if (name == "ctg") {
    *fn = my_ctg;
    return true;
  }
  if (name == "ln") {
    *fn = my_ln;
    return true;
  }
  if (name == "exp") {
    *fn = my_exp;
    return true;
  }
  if (name == "abs") {
    *fn = my_abs;
    return true;
  }
  return false;
}

DLinkedList<Lexem> Parser::Parse(const std::string& input) {
  DLinkedList<Lexem> result;
  int i = 0;
  int n = static_cast<int>(input.size());

  while (i < n) {
    char c = input[i];

    // 1. Пробелы
    if (c == ' ' || c == '\t') {
      ++i;
      continue;
    }

    // 2. Число (константа)
    if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
      int start = i;
      bool has_dot = false;
      std::string num;
      while (i < n) {
        char ch = input[i];
        if (std::isdigit(static_cast<unsigned char>(ch))) {
          num += ch;
          ++i;
        } else if (ch == '.') {
          if (has_dot) ThrowError(input, i, "two dots in number");
          has_dot = true;
          num += ch;
          ++i;
        } else {
          break;
        }
      }
      if (num == ".") ThrowError(input, start, "invalid number");
      result.push_back(Lexem(num, Constant, std::stod(num)));
      continue;
    }

    // 3. Буквы (функции и переменные)
    if (std::isalpha(static_cast<unsigned char>(c))) {
      int start = i;
      std::string name;

      // Читаем все подряд идущие буквы
      while (i < n && std::isalpha(static_cast<unsigned char>(input[i]))) {
        name += input[i];
        ++i;
      }

      // Если после букв идет '_', значит это переменная вида x_1
      if (i < n && input[i] == '_') {
        if (name.size() != 1) {
          ThrowError(input, start,
                     "invalid variable name (single letter before '_')");
        }
        name += '_';
        ++i;
        if (i >= n || !std::isdigit(static_cast<unsigned char>(input[i]))) {
          ThrowError(input, i, "expected digit after '_'");
        }
        while (i < n && std::isdigit(static_cast<unsigned char>(input[i]))) {
          name += input[i];
          ++i;
        }
        result.push_back(Lexem(name, Variable));
        continue;
      }

      // Если это не x_1, проверяем, является ли это известной функцией (sin,
      // abs и т.д.)
      double (*fn)(double) = nullptr;
      if (IsKnownFunction(name, &fn)) {
        result.push_back(Lexem(name, Function, DBL_MAX, 3, fn));
        continue;
      }

      // Если не функция и не x_1, значит это обычная переменная (должна быть 1
      // буква)
      if (name.size() != 1) {
        ThrowError(input, start,
                   "unknown function or invalid variable name '" + name + "'");
      }

      result.push_back(Lexem(name, Variable));
      continue;
    }

    // 4. Скобки
    if (c == '(') {
      result.push_back(Lexem("(", OpenBracket));
      ++i;
      continue;
    }
    if (c == ')') {
      result.push_back(Lexem(")", ClosedBracket));
      ++i;
      continue;
    }

    // 5. Операторы
    if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
      int prio = 1;
      if (c == '*' || c == '/') {
        prio = 2;
      } else if (c == '^') {
        prio = 4;
      }
      result.push_back(Lexem(std::string(1, c), Operator, DBL_MAX, prio));
      ++i;
      continue;
    }

    // 6. Неизвестный символ
    ThrowError(input, i, std::string("invalid character '") + c + "'");
  }

  return result;
}
