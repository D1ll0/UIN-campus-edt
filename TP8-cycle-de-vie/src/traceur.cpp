#include "traceur.hpp"
#include <iostream>
#include <utility>

int Traceur::copies_ = 0;

Traceur::Traceur(std::string nom)
    : nom_{std::move(nom)}
{
    std::cout << "+ construction de " << nom_ << '\n';
}

Traceur::Traceur(const Traceur& autre)
    : nom_{autre.nom_}
{
    ++copies_;
    std::cout << "copie de " << nom_ << '\n';
}

Traceur::~Traceur()
{
    std::cout << "- destruction de " << nom_ << '\n';
}

void Traceur::reinitialiserCopies()
{
    copies_ = 0;
}

int Traceur::nombreCopies()
{
    return copies_;
}
