// Copyright 2026 Maxim Onotin
// src/MathFunctions.cpp
#include "..//lab_calculator/MathFunctions.h"

#include <stdexcept>

static const double kPi = 3.14159265358979323846;

// Приводим угол к [-pi, pi], чтобы ряд быстро сходился
static double NormalizeAngle(double x) {
  while (x > kPi) x -= 2.0 * kPi;
  while (x < -kPi) x += 2.0 * kPi;
  return x;
}

// sin(x) = x - x^3/3! + x^5/5! - ...
double my_sin(double x) {
  x = NormalizeAngle(x);
  double term = x;
  double sum = x;
  int n = 1;
  for (int i = 0; i < 15; ++i) {
    term = -term * x * x / ((2.0 * n) * (2.0 * n + 1.0));
    sum += term;
    ++n;
  }
  return sum;
}

// cos(x) = 1 - x^2/2! + x^4/4! - ...
double my_cos(double x) {
  x = NormalizeAngle(x);
  double term = 1.0;
  double sum = 1.0;
  int n = 1;
  for (int i = 0; i < 15; ++i) {
    term = -term * x * x / ((2.0 * n - 1.0) * (2.0 * n));
    sum += term;
    ++n;
  }
  return sum;
}

double my_tg(double x) {
  double c = my_cos(x);
  if (c > -1e-12 && c < 1e-12) {
    throw std::runtime_error("tg: division by zero");
  }
  return my_sin(x) / c;
}

double my_ctg(double x) {
  double s = my_sin(x);
  if (s > -1e-12 && s < 1e-12) {
    throw std::runtime_error("ctg: division by zero");
  }
  return my_cos(x) / s;
}

// ln(x) = 2 * (t + t^3/3 + t^5/5 + ...), t = (x-1)/(x+1)
double my_ln(double x) {
  if (x <= 0.0) throw std::runtime_error("ln: argument must be > 0");
  double t = (x - 1.0) / (x + 1.0);
  double t2 = t * t;
  double term = t;
  double sum = 0.0;
  for (int n = 1; n <= 200; ++n) {
    sum += term / (2.0 * n - 1.0);
    term *= t2;
  }
  return 2.0 * sum;
}

// exp(x) = 1 + x + x^2/2! + ...
double my_exp(double x) {
  double term = 1.0;
  double sum = 1.0;
  for (int n = 1; n <= 50; ++n) {
    term *= x / n;
    sum += term;
  }
  return sum;
}

double my_abs(double x) { return x < 0.0 ? -x : x; }
