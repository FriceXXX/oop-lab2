#include "polynomial.h"

#include <algorithm>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <utility>

Polynomial::Polynomial(int degree)
    : coefficients_(degree < 0 ? nullptr : new double[static_cast<std::size_t>(degree) + 1]{}),
      degree_(degree) {}

Polynomial::Polynomial(const double* coefficients, int degree) {
    if (degree < -1 || (degree >= 0 && !coefficients)) {
        throw std::invalid_argument("Invalid coefficients or degree");
    }
    while (degree >= 0 && coefficients[degree] == 0.0) {
        --degree;
    }
    if (degree >= 0) {
        const auto count = static_cast<std::size_t>(degree) + 1;
        coefficients_ = new double[count];
        std::copy_n(coefficients, count, coefficients_);
        degree_ = degree;
    }
}

Polynomial::Polynomial(const Polynomial& other)
    : Polynomial(other.coefficients_, other.degree_) {}

Polynomial::Polynomial(Polynomial&& other) noexcept {
    swap(other);
}

Polynomial& Polynomial::operator=(Polynomial other) noexcept {
    swap(other);
    return *this;
}

Polynomial::~Polynomial() {
    delete[] coefficients_;
}

void Polynomial::swap(Polynomial& other) noexcept {
    std::swap(coefficients_, other.coefficients_);
    std::swap(degree_, other.degree_);
}

int Polynomial::degree() const noexcept {
    return degree_;
}

double Polynomial::coefficient(int exponent) const noexcept {
    return exponent >= 0 && exponent <= degree_ ? coefficients_[exponent] : 0.0;
}

double Polynomial::evaluate(double x) const noexcept {
    if (degree_ < 0) {
        return 0.0;
    }
    double result = coefficients_[degree_];
    for (int i = degree_ - 1; i >= 0; --i) {
        result = result * x + coefficients_[i];
    }
    return result;
}

void Polynomial::print(std::ostream& out) const {
    if (degree_ < 0) {
        out << '0';
        return;
    }
    bool first = true;
    for (std::size_t i = 0; i <= static_cast<std::size_t>(degree_); ++i) {
        const double value = coefficients_[i];
        if (value == 0.0) {
            continue;
        }
        if (!first) {
            out << (value < 0 ? " - " : " + ");
        } else if (value < 0) {
            out << '-';
        }
        const double magnitude = value < 0 ? -value : value;
        if (i == 0 || magnitude != 1.0) {
            out << magnitude;
        }
        if (i > 0) {
            out << 'x';
        }
        if (i > 1) {
            out << '^' << i;
        }
        first = false;
    }
}

void Polynomial::trim() {
    if (degree_ >= 0 && coefficients_[degree_] == 0.0) {
        Polynomial trimmed(coefficients_, degree_);
        swap(trimmed);
    }
}

void Polynomial::add_scaled(const Polynomial& other, double factor) {
    Polynomial result(std::max(degree_, other.degree_));
    const auto count = static_cast<std::size_t>(result.degree_ + 1LL);
    for (std::size_t i = 0; i < count; ++i) {
        const auto exponent = static_cast<int>(i);
        result.coefficients_[i] = coefficient(exponent) + factor * other.coefficient(exponent);
    }
    result.trim();
    swap(result);
}

void Polynomial::add(const Polynomial& other) {
    add_scaled(other, 1.0);
}

void Polynomial::sub(const Polynomial& other) {
    add_scaled(other, -1.0);
}

void Polynomial::mul(const Polynomial& other) {
    if (degree_ < 0 || other.degree_ < 0) {
        Polynomial zero;
        swap(zero);
        return;
    }
    if (degree_ > std::numeric_limits<int>::max() - other.degree_) {
        throw std::length_error("Polynomial degree is too large");
    }
    Polynomial result(degree_ + other.degree_);
    const auto left_count = static_cast<std::size_t>(degree_) + 1;
    const auto right_count = static_cast<std::size_t>(other.degree_) + 1;
    for (std::size_t i = 0; i < left_count; ++i) {
        for (std::size_t j = 0; j < right_count; ++j) {
            result.coefficients_[i + j] += coefficients_[i] * other.coefficients_[j];
        }
    }
    result.trim();
    swap(result);
}

Polynomial Polynomial::pow(std::size_t n) const {
    const double one = 1.0;
    Polynomial result(&one, 0);
    for (std::size_t i = 0; i < n; ++i) {
        result.mul(*this);
    }
    return result;
}
