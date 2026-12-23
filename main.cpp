#include "polynomial.h"

#include <iostream>

int main() {
    const double coefficients[]{1, 1};
    const Polynomial p(coefficients, 1);
    std::cout << "p(x) = ";
    p.print(std::cout);
    std::cout << "\np(x)^3 = ";
    p.pow(3).print(std::cout);
    std::cout << "\np(x)^0 = ";
    p.pow(0).print(std::cout);
    std::cout << '\n';
}
