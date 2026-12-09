// Copyright 2026 Maxim Onotin
#define _USE_MATH_DEFINES
#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>

#include "Expression.cpp"
#include "Expression.h"
#include "MathFunctions.cpp"
#include "MathFunctions.h"
#include "Parser.cpp"

TEST(MathFunctionsTest, SinBasic) {
  EXPECT_NEAR(my_sin(0.0), 0.0, 1e-9);
  EXPECT_NEAR(my_sin(M_PI / 2.0), 1.0, 1e-6);
  EXPECT_NEAR(my_sin(M_PI), 0.0, 1e-6);
  EXPECT_NEAR(my_sin(-M_PI / 2.0), -1.0, 1e-6);
}

TEST(MathFunctionsTest, CosBasic) {
  EXPECT_NEAR(my_cos(0.0), 1.0, 1e-9);
  EXPECT_NEAR(my_cos(M_PI), -1.0, 1e-6);
  EXPECT_NEAR(my_cos(M_PI / 2.0), 0.0, 1e-6);
}

TEST(MathFunctionsTest, TgBasic) {
  EXPECT_NEAR(my_tg(0.0), 0.0, 1e-9);
  EXPECT_NEAR(my_tg(M_PI / 4.0), 1.0, 1e-6);
}

TEST(MathFunctionsTest, CtgBasic) {
  EXPECT_NEAR(my_ctg(M_PI / 4.0), 1.0, 1e-6);
  EXPECT_THROW(my_ctg(0.0), std::runtime_error);
}

TEST(MathFunctionsTest, LnBasic) {
  EXPECT_NEAR(my_ln(1.0), 0.0, 1e-6);
  EXPECT_NEAR(my_ln(M_E), 1.0, 1e-6);
  EXPECT_THROW(my_ln(0.0), std::runtime_error);
  EXPECT_THROW(my_ln(-5.0), std::runtime_error);
}

TEST(MathFunctionsTest, ExpBasic) {
  EXPECT_NEAR(my_exp(0.0), 1.0, 1e-9);
  EXPECT_NEAR(my_exp(1.0), M_E, 1e-6);
  EXPECT_NEAR(my_exp(-1.0), 1.0 / M_E, 1e-6);
}

TEST(MathFunctionsTest, AbsBasic) {
  EXPECT_NEAR(my_abs(5.0), 5.0, 1e-9);
  EXPECT_NEAR(my_abs(-5.0), 5.0, 1e-9);
  EXPECT_NEAR(my_abs(0.0), 0.0, 1e-9);
}

TEST(ParserTest, EmptyExpressionThrows) {
  Expression e;
  EXPECT_THROW(e.Create(""), std::runtime_error);
  EXPECT_THROW(e.Create("   "), std::runtime_error);
}

TEST(ParserTest, TwoDotsThrows) {
  Expression e;
  EXPECT_THROW(e.Create("3.14.3"), std::runtime_error);
}

TEST(ParserTest, InvalidCharThrows) {
  Expression e;
  EXPECT_THROW(e.Create("2 & 3"), std::runtime_error);
  EXPECT_THROW(e.Create("2 % 3"), std::runtime_error);
  EXPECT_THROW(e.Create("2 @ 3"), std::runtime_error);
}

TEST(ParserTest, MismatchedBracketsThrows) {
  Expression e;
  EXPECT_THROW(e.Create("(2 + 3"), std::runtime_error);
  EXPECT_THROW(e.Create("2 + 3)"), std::runtime_error);
  EXPECT_THROW(e.Create("((2 + 3)"), std::runtime_error);
}

TEST(ParserTest, UnknownFunctionThrows) {
  Expression e;
  EXPECT_THROW(e.Create("qwerty(5)"), std::runtime_error);
  EXPECT_THROW(e.Create("Sin(5)"), std::runtime_error);
}

TEST(ParserTest, InvalidVariableNameThrows) {
  Expression e;
  EXPECT_THROW(e.Create("xx + 2"), std::runtime_error);
  EXPECT_THROW(e.Create("x_ + 2"), std::runtime_error);
}

TEST(ParserTest, SpacesAreIgnored) {
  Expression e;
  e.Create("  2   +   3   *   4  ");
  EXPECT_NEAR(e.Evaluate(), 14.0, 1e-9);
}

TEST(ExpressionTest, SimpleAddition) {
  Expression e;
  e.Create("2 + 3");
  EXPECT_NEAR(e.Evaluate(), 5.0, 1e-9);
}

TEST(ExpressionTest, SimpleSubtraction) {
  Expression e;
  e.Create("10 - 4");
  EXPECT_NEAR(e.Evaluate(), 6.0, 1e-9);
}

TEST(ExpressionTest, SimpleMultiplication) {
  Expression e;
  e.Create("6 * 7");
  EXPECT_NEAR(e.Evaluate(), 42.0, 1e-9);
}

TEST(ExpressionTest, SimpleDivision) {
  Expression e;
  e.Create("10 / 4");
  EXPECT_NEAR(e.Evaluate(), 2.5, 1e-9);
}

TEST(ExpressionTest, OperatorPriority) {
  Expression e;
  e.Create("2 + 3 * 4");
  EXPECT_NEAR(e.Evaluate(), 14.0, 1e-9);

  e.Create("2 * 3 + 4");
  EXPECT_NEAR(e.Evaluate(), 10.0, 1e-9);

  e.Create("2 + 3 * 4 - 5");
  EXPECT_NEAR(e.Evaluate(), 9.0, 1e-9);
}

TEST(ExpressionTest, ParenthesesPriority) {
  Expression e;
  e.Create("(2 + 3) * 4");
  EXPECT_NEAR(e.Evaluate(), 20.0, 1e-9);

  e.Create("2 * (3 + 4)");
  EXPECT_NEAR(e.Evaluate(), 14.0, 1e-9);

  e.Create("((2 + 3) * (4 - 1))");
  EXPECT_NEAR(e.Evaluate(), 15.0, 1e-9);
}

TEST(ExpressionTest, UnaryMinusAtStart) {
  Expression e;
  e.Create("-5 + 3");
  EXPECT_NEAR(e.Evaluate(), -2.0, 1e-9);

  e.Create("-5");
  EXPECT_NEAR(e.Evaluate(), -5.0, 1e-9);
}

TEST(ExpressionTest, UnaryMinusAfterOperator) {
  Expression e;
  e.Create("2 * -3");
  EXPECT_NEAR(e.Evaluate(), -6.0, 1e-9);

  e.Create("2 - -3");
  EXPECT_NEAR(e.Evaluate(), 5.0, 1e-9);
}

TEST(ExpressionTest, UnaryMinusBeforeBracket) {
  Expression e;
  e.Create("-(2 + 3)");
  EXPECT_NEAR(e.Evaluate(), -5.0, 1e-9);
}

TEST(ExpressionTest, PowerRightAssociativity) {
  Expression e;
  e.Create("2 ^ 3 ^ 2");
  EXPECT_NEAR(e.Evaluate(), 512.0, 1e-9);
}

TEST(ExpressionTest, DecimalNumbers) {
  Expression e;
  e.Create("3.5 + 2.1");
  EXPECT_NEAR(e.Evaluate(), 5.6, 1e-9);
}

TEST(ExpressionTest, VariablesSimple) {
  Expression e;
  e.Create("x + y");
  e.SetVariable("x", 2.0);
  e.SetVariable("y", 3.0);
  EXPECT_NEAR(e.Evaluate(), 5.0, 1e-9);
}

TEST(ExpressionTest, VariablesWithSubscript) {
  Expression e;
  e.Create("x_1 + x_2");
  e.SetVariable("x_1", 10.0);
  e.SetVariable("x_2", 20.0);
  EXPECT_NEAR(e.Evaluate(), 30.0, 1e-9);
}

TEST(ExpressionTest, VariableSetTwice) {
  Expression e;
  e.Create("x");
  e.SetVariable("x", 5.0);
  EXPECT_NEAR(e.Evaluate(), 5.0, 1e-9);
  e.SetVariable("x", 10.0);
  EXPECT_NEAR(e.Evaluate(), 10.0, 1e-9);
}

TEST(ExpressionTest, FunctionsWithConstant) {
  Expression e;
  e.Create("abs(-7)");
  EXPECT_NEAR(e.Evaluate(), 7.0, 1e-9);
}

TEST(ExpressionTest, FunctionsWithExpression) {
  Expression e;
  e.Create("abs(2 - 5)");
  EXPECT_NEAR(e.Evaluate(), 3.0, 1e-9);
}

TEST(ExpressionTest, NestedFunctions) {
  Expression e;
  e.Create("abs(abs(-5))");
  EXPECT_NEAR(e.Evaluate(), 5.0, 1e-9);
}

TEST(ExpressionTest, DivisionByZeroThrows) {
  Expression e;
  e.Create("1 / 0");
  EXPECT_THROW(e.Evaluate(), std::runtime_error);
}

TEST(ExpressionTest, UnsetVariableThrows) {
  Expression e;
  e.Create("x + y");
  EXPECT_THROW(e.Evaluate(), std::runtime_error);
}

TEST(ExpressionTest, TwoOperatorsInRowThrows) {
  Expression e;
  EXPECT_THROW(e.Create("2 * + 3"), std::runtime_error);
}

TEST(ExpressionTest, OnlyOperatorThrows) {
  Expression e;
  EXPECT_THROW(e.Create("+"), std::runtime_error);
  EXPECT_THROW(e.Create("*"), std::runtime_error);
}

TEST(ExpressionTest, DemoExpressionFromTask) {
  Expression e;
  e.Create("x_1 * sin(y + 7) + y * (-abs(x_2 - 17) + 23)");
  e.SetVariable("x_1", 1.0);
  e.SetVariable("x_2", 3.0);
  e.SetVariable("y", 2.0);

  double x_1 = 1.0;
  double x_2 = 3.0;
  double y = 2.0;
  double expected = x_1 * std::sin(y + 7) + y * (-std::abs(x_2 - 17) + 23);

  EXPECT_NEAR(e.Evaluate(), expected, 1e-6);
}
