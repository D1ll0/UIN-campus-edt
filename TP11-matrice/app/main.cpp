#include "matrice.hpp"
#include <iostream>
#include <iomanip>

int main() {
    Matrice notes{
        {12.0, 15.0, 9.0},
        {14.0, 11.0, 16.0},
        {8.0, 10.0, 12.0},
        {17.0, 13.5, 15.0}
    };

    Matrice coefficients{
        {4.0},
        {3.0},
        {2.0}
    };

    Matrice moyennes = (notes * coefficients) * (1.0 / 9.0);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Notes :\n" << notes;
    std::cout << "Moyennes ponderees :\n" << moyennes;

    return 0;
}
