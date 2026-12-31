#ifndef MATRICE_HPP
#define MATRICE_HPP

#include <vector>
#include <initializer_list>
#include <iostream>

class Matrice {
private:
    std::size_t nb_lignes;
    std::size_t nb_colonnes;
    std::vector<double> donnees;

public:
    Matrice(std::size_t lignes, std::size_t colonnes, double valeur = 0.0);
    Matrice(std::initializer_list<std::initializer_list<double>> valeurs);

    std::size_t lignes() const;
    std::size_t colonnes() const;

    double& operator()(std::size_t i, std::size_t j);
    const double& operator()(std::size_t i, std::size_t j) const;

    Matrice& operator+=(const Matrice& autre);
    Matrice& operator-=(const Matrice& autre);
    Matrice& operator*=(double scalaire);

    Matrice operator+(const Matrice& autre) const;
    Matrice operator-(const Matrice& autre) const;
    Matrice operator*(double scalaire) const;
    Matrice operator*(const Matrice& autre) const;

    bool operator==(const Matrice& autre) const;

    Matrice transposee() const;

    friend Matrice operator*(double scalaire, const Matrice& matrice);
    friend std::ostream& operator<<(std::ostream& os, const Matrice& matrice);
};

#endif
