#include "polynomial.h"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <utility>

TEST(Polynomial, ZeroHasDegreeMinusOne) {
    const Polynomial zero;
    EXPECT_EQ(zero.degree(), -1);
    EXPECT_EQ(zero.evaluate(17), 0);
    EXPECT_EQ(zero.coefficient(0), 0);
}

TEST(Polynomial, TrimsTrailingZeros) {
    const double coefficients[]{0, 2, 0, 0};
    const Polynomial p(coefficients, 3);
    EXPECT_EQ(p.degree(), 1);
    EXPECT_EQ(p.evaluate(3), 6);
}

TEST(Polynomial, ValidatesInput) {
    EXPECT_THROW(Polynomial(nullptr, 1), std::invalid_argument);
    EXPECT_THROW(Polynomial(nullptr, -2), std::invalid_argument);
}

TEST(Polynomial, CopyIsIndependent) {
    const double coefficients[]{1, 2};
    const Polynomial p(coefficients, 1);
    Polynomial copy(p);
    copy.add(p);
    EXPECT_EQ(p.evaluate(1), 3);
    EXPECT_EQ(copy.evaluate(1), 6);
}

TEST(Polynomial, CopyAssignmentAndSelfAssignment) {
    const double coefficients[]{3, 5};
    Polynomial source(coefficients, 1);
    Polynomial destination;
    destination = source;
    const Polynomial& alias = destination;
    destination = alias;
    source.sub(source);
    EXPECT_EQ(destination.evaluate(1), 8);
}

TEST(Polynomial, MoveLeavesSourceEmpty) {
    const double coefficients[]{3, 5};
    Polynomial source(coefficients, 1);
    Polynomial moved(std::move(source));
    EXPECT_EQ(source.degree(), -1);
    Polynomial assigned;
    assigned = std::move(moved);
    EXPECT_EQ(moved.degree(), -1);
    EXPECT_EQ(assigned.evaluate(1), 8);
}

TEST(Polynomial, AddZeroAndSubtractSelf) {
    const double coefficients[]{4, 0, 2};
    Polynomial p(coefficients, 2);
    p.add(Polynomial{});
    EXPECT_EQ(p.evaluate(2), 12);
    p.sub(p);
    EXPECT_EQ(p.degree(), -1);
}

TEST(Polynomial, AddsDifferentDegrees) {
    const double a[]{1, 2};
    const double b[]{0, 1, 1};
    Polynomial p(a, 1);
    p.add(Polynomial(b, 2));
    EXPECT_EQ(p.degree(), 2);
    EXPECT_EQ(p.evaluate(2), 11);
}

TEST(Polynomial, MultipliesByConvolution) {
    const double a[]{1, 2};
    const double b[]{0, 1, 1};
    Polynomial p(a, 1);
    p.mul(Polynomial(b, 2));
    EXPECT_EQ(p.degree(), 3);
    EXPECT_EQ(p.coefficient(1), 1);
    EXPECT_EQ(p.coefficient(2), 3);
    EXPECT_EQ(p.coefficient(3), 2);
}

TEST(Polynomial, PrintUsesSignsAndPowers) {
    const double coefficients[]{1, -2, 0, 1};
    const Polynomial p(coefficients, 3);
    std::ostringstream stream;
    p.print(stream);
    EXPECT_EQ(stream.str(), "1 - 2x + x^3");
}

TEST(Variant9, CubeOfOnePlusX) {
    const double coefficients[]{1, 1};
    const Polynomial p(coefficients, 1);
    const auto result = p.pow(3);
    EXPECT_EQ(result.degree(), 3);
    EXPECT_EQ(result.coefficient(0), 1);
    EXPECT_EQ(result.coefficient(1), 3);
    EXPECT_EQ(result.coefficient(2), 3);
    EXPECT_EQ(result.coefficient(3), 1);
    EXPECT_EQ(p.degree(), 1);
}

TEST(Variant9, ZeroPowerReturnsOne) {
    const double coefficients[]{1, 1};
    EXPECT_EQ(Polynomial(coefficients, 1).pow(0).evaluate(4), 1);
    EXPECT_EQ(Polynomial{}.pow(0).degree(), 0);
    EXPECT_EQ(Polynomial{}.pow(0).coefficient(0), 1);
}

TEST(Variant9, PowersOfZeroAndSingleCoefficient) {
    const double constant = -2;
    EXPECT_EQ(Polynomial{}.pow(3).degree(), -1);
    EXPECT_EQ(Polynomial(&constant, 0).pow(3).coefficient(0), -8);
}
