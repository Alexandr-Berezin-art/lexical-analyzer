#include <gtest.h>
#include "ArithmeticExpression.h"


TEST(ArithmeticExpression, ThrowsOnEmptyExpression) {
    EXPECT_ANY_THROW( ArithmeticExpression ex(""); );
}

TEST(ArithmeticExpression, ThrowsOnInvalidExpressionWithOP) {
    EXPECT_ANY_THROW({
        ArithmeticExpression ex("1++2");
        });
}

TEST(ArithmeticExpression, ThrowsOnInvalidExpressionWithBrackets) {
    EXPECT_ANY_THROW(
        ArithmeticExpression ex(")1+2");
        );
    EXPECT_ANY_THROW(
        ArithmeticExpression ex("(1+2");
        );
    EXPECT_ANY_THROW(
        ArithmeticExpression ex("(1+2))");
        );
    EXPECT_ANY_THROW(
        ArithmeticExpression ex("(1+2))");
        );
    EXPECT_ANY_THROW({
        ArithmeticExpression ex("1(+2");
        });
    EXPECT_ANY_THROW({
        ArithmeticExpression ex("1+)2");
        });
}

TEST(ArithmeticExpression, ExpressionWithOneElement) {
    ArithmeticExpression ex("0");
    EXPECT_EQ(ex.getExpression(), "0");
    EXPECT_DOUBLE_EQ(ex.getResult(), 0.0);
    EXPECT_FALSE(ex.getPostfixString().empty());
}

TEST(ArithmeticExpression, ExpressionWithManyBrackets) {
    ArithmeticExpression ex("-( ( -8)  )");
    EXPECT_EQ(ex.getExpression(), "-( ( -8)  )");
    EXPECT_DOUBLE_EQ(ex.getResult(), 8.0);
    EXPECT_FALSE(ex.getPostfixString().empty());
}

TEST(ArithmeticExpression, ComputesSimpleAdd) {
    ArithmeticExpression ex("2+2");
    EXPECT_EQ(ex.getExpression(), "2+2");
    EXPECT_DOUBLE_EQ(ex.getResult(), 4.0);
    EXPECT_FALSE(ex.getPostfixString().empty());
}

TEST(ArithmeticExpression, RespectsOperatorPrecedence) {
    ArithmeticExpression ex("2+2*3");
    EXPECT_DOUBLE_EQ(ex.getResult(), 8.0);
}

TEST(ArithmeticExpression, RespectsParentheses) {
    ArithmeticExpression ex("(2+2)*3");
    EXPECT_DOUBLE_EQ(ex.getResult(), 12.0);
}

TEST(ArithmeticExpression, SpacesIfSupportedByAnalys) {
    ArithmeticExpression ex("  10 +  5 ");
    EXPECT_DOUBLE_EQ(ex.getResult(), 15.0);
}

TEST(ArithmeticExpression, DivisionByZero) {
    EXPECT_ANY_THROW(
        ArithmeticExpression ex("10 / 0");
        );
}

TEST(ArithmeticExpression, DivisionGivesFraction) {
    // Если деление возвращает double.
    ArithmeticExpression ex("10/4");
    EXPECT_NEAR(ex.getResult(), 2.5, 1e-12);
}

TEST(ArithmeticExpression, PostfixIsStableForValidExpression) {
    ArithmeticExpression ex("3*(4+5)");
    const std::string postfix = ex.getPostfixString();

    EXPECT_EQ(ex.getExpression(), "3*(4+5)");
    EXPECT_FALSE(postfix.empty());
    EXPECT_DOUBLE_EQ(ex.getResult(), 27.0);
}
