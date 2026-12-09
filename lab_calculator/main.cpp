// Copyright 2026 Maxim Onotin
#include <iostream>
#include <limits>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "..//lab_calculator/Expression.h"
#include "..//lib_dlist/d_list.h"

static std::string ReadLine() {
  std::string s;
  std::getline(std::cin, s);
  return s;
}

static double ReadDouble() {
  double v;
  while (!(std::cin >> v)) {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Ошибка ввода. Введите число: ";
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  return v;
}

static void PrintState(const Expression& expr) {
  std::cout << "\nТекущее выражение:\n";
  if (expr.GetSource().empty()) {
    std::cout << "  (не задано)\n";
  } else {
    std::cout << "  " << expr.GetSource() << "\n";
  }

  std::cout << "\nПеременные и значения:\n  ";
  DLinkedList<std::string> names = expr.GetVariableNames();
  if (names.is_empty()) {
    std::cout << "(нет переменных)\n";
  } else {
    int idx = 0;
    for (auto it = names.begin(); it != names.end(); ++it, ++idx) {
      double v = 0.0;
      std::cout << *it << " = ";
      if (expr.GetVariableValue(*it, v)) {
        std::cout << v;
      } else {
        std::cout << "?";
      }
      // Запятая между элементами
      auto next = it;
      ++next;
      if (next != names.end()) std::cout << ", ";
    }
    std::cout << "\n";
  }
  std::cout << "\n";
}

int main() {
  setlocale(LC_ALL, "Russian");
  Expression expr;

  // Демонстрационное выражение из ТЗ
  try {
    expr.Create("x_1 * sin(y + 7) + y * (-abs(x_2 - 17) + 23)");
  } catch (const std::exception&) {
    // если вдруг не создастся — продолжаем с пустым
  }

  while (true) {
    PrintState(expr);

    std::cout << "Меню:\n";
    std::cout << "1. Создать новое выражение\n";
    std::cout << "2. Задать переменные\n";
    std::cout << "3. Вычислить значение выражения\n";
    std::cout << "0. Выход\n";
    std::cout << "Ваш выбор: ";

    int choice;
    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Ошибка ввода.\n";
      continue;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 0) break;

    if (choice == 1) {
      std::cout << "Введите выражение: ";
      std::string s = ReadLine();
      try {
        expr.Create(s);
        std::cout << "Выражение успешно создано.\n";
      } catch (const std::exception& e) {
        std::cout << "\nОШИБКА:\n" << e.what() << "\n";
      }
    } else if (choice == 2) {
      if (expr.IsEmpty()) {
        std::cout << "Сначала создайте выражение.\n";
        continue;
      }
      DLinkedList<std::string> names = expr.GetVariableNames();
      if (names.is_empty()) {
        std::cout << "В выражении нет переменных.\n";
        continue;
      }
      for (auto it = names.begin(); it != names.end(); ++it) {
        std::cout << "Введите " << *it << " = ";
        double v = ReadDouble();
        expr.SetVariable(*it, v);
      }
      std::cout << "Переменные заданы.\n";
    } else if (choice == 3) {
      try {
        double r = expr.Evaluate();
        std::cout << "Результат: " << r << "\n";
      } catch (const std::exception& e) {
        std::cout << "\nОШИБКА ВЫЧИСЛЕНИЯ:\n" << e.what() << "\n";
      }
    } else {
      std::cout << "Неверный выбор.\n";
    }
  }

  return 0;
}
