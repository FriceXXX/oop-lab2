#pragma once

#include <cstddef>
#include <iosfwd>

class Polynomial {
public:
    Polynomial() noexcept = default;
    Polynomial(const double* coefficients, int degree);
    Polynomial(const Polynomial& other);
    Polynomial(Polynomial&& other) noexcept;
    Polynomial& operator=(Polynomial other) noexcept;
    ~Polynomial();

    void swap(Polynomial& other) noexcept;
    int degree() const noexcept;
    double coefficient(int exponent) const noexcept;
    double evaluate(double x) const noexcept;
    void print(std::ostream& out) const;

    void add(const Polynomial& other);
    void sub(const Polynomial& other);
    void mul(const Polynomial& other);
    Polynomial pow(std::size_t n) const;

private:
    explicit Polynomial(int degree);
    void trim();
    void add_scaled(const Polynomial& other, double factor);

    double* coefficients_ = nullptr;
    int degree_ = -1;
};
