#include "matrice.hpp"
#include <cassert>
#include <stdexcept>

Matrice::Matrice(std::size_t lignes, std::size_t colonnes, double valeur)
    : nb_lignes(lignes),
      nb_colonnes(colonnes),
      donnees(lignes * colonnes, valeur) {}

Matrice::Matrice(
    std::initializer_list<std::initializer_list<double>> valeurs
) {
    nb_lignes = valeurs.size();
    nb_colonnes = valeurs.size() == 0 ? 0 : valeurs.begin()->size();

    for (const auto& ligne : valeurs) {
        if (ligne.size() != nb_colonnes) {
            throw std::invalid_argument("Toutes les lignes doivent avoir la meme taille.");
        }

        donnees.insert(donnees.end(), ligne.begin(), ligne.end());
    }
}

std::size_t Matrice::lignes() const {
    return nb_lignes;
}

std::size_t Matrice::colonnes() const {
    return nb_colonnes;
}

double& Matrice::operator()(std::size_t i, std::size_t j) {
    assert(i < nb_lignes && j < nb_colonnes);
    return donnees[i * nb_colonnes + j];
}

const double& Matrice::operator()(std::size_t i, std::size_t j) const {
    assert(i < nb_lignes && j < nb_colonnes);
    return donnees[i * nb_colonnes + j];
}

Matrice& Matrice::operator+=(const Matrice& autre) {
    if (nb_lignes != autre.nb_lignes || nb_colonnes != autre.nb_colonnes) {
        throw std::invalid_argument("Dimensions incompatibles pour l'addition.");
    }

    for (std::size_t i = 0; i < donnees.size(); ++i) {
        donnees[i] += autre.donnees[i];
    }

    return *this;
}

Matrice& Matrice::operator-=(const Matrice& autre) {
    if (nb_lignes != autre.nb_lignes || nb_colonnes != autre.nb_colonnes) {
        throw std::invalid_argument("Dimensions incompatibles pour la soustraction.");
    }

    for (std::size_t i = 0; i < donnees.size(); ++i) {
        donnees[i] -= autre.donnees[i];
    }

    return *this;
}

Matrice& Matrice::operator*=(double scalaire) {
    for (double& valeur : donnees) {
        valeur *= scalaire;
    }

    return *this;
}

Matrice Matrice::operator+(const Matrice& autre) const {
    Matrice resultat = *this;
    resultat += autre;
    return resultat;
}

Matrice Matrice::operator-(const Matrice& autre) const {
    Matrice resultat = *this;
    resultat -= autre;
    return resultat;
}

Matrice Matrice::operator*(double scalaire) const {
    Matrice resultat = *this;
    resultat *= scalaire;
    return resultat;
}

Matrice operator*(double scalaire, const Matrice& matrice) {
    return matrice * scalaire;
}

Matrice Matrice::operator*(const Matrice& autre) const {
    if (nb_colonnes != autre.nb_lignes) {
        throw std::invalid_argument("Dimensions incompatibles pour le produit matriciel.");
    }

    Matrice resultat(nb_lignes, autre.nb_colonnes);

    for (std::size_t i = 0; i < nb_lignes; ++i) {
        for (std::size_t j = 0; j < autre.nb_colonnes; ++j) {
            for (std::size_t k = 0; k < nb_colonnes; ++k) {
                resultat(i, j) += (*this)(i, k) * autre(k, j);
            }
        }
    }

    return resultat;
}

bool Matrice::operator==(const Matrice& autre) const {
    return nb_lignes == autre.nb_lignes &&
           nb_colonnes == autre.nb_colonnes &&
           donnees == autre.donnees;
}

Matrice Matrice::transposee() const {
    Matrice resultat(nb_colonnes, nb_lignes);

    for (std::size_t i = 0; i < nb_lignes; ++i) {
        for (std::size_t j = 0; j < nb_colonnes; ++j) {
            resultat(j, i) = (*this)(i, j);
        }
    }

    return resultat;
}

std::ostream& operator<<(std::ostream& os, const Matrice& matrice) {
    for (std::size_t i = 0; i < matrice.nb_lignes; ++i) {
        for (std::size_t j = 0; j < matrice.nb_colonnes; ++j) {
            os << matrice(i, j) << '\t';
        }
        os << '\n';
    }

    return os;
}
