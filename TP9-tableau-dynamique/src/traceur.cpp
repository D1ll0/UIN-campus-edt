#include "traceur.hpp"
#include <iostream>
#include <utility>

Traceur::Traceur(std::string nom) : nom_{std::move(nom)}
{
    std::cout << "+ construction de " << nom_ << '\n';
}

Traceur::Traceur(const Traceur& autre) : nom_{autre.nom_}
{
    ++copies_;
    std::cout << "copie de " << nom_ << '\n';
}

Traceur::Traceur(Traceur&& autre) noexcept
    : nom_{std::move(autre.nom_)}
{
    ++deplacements_;
    autre.nom_ = "(deplace)";
    std::cout << "~ deplacement : " << nom_ << '\n';
}

Traceur::~Traceur()
{
    std::cout << "- destruction de " << nom_ << '\n';
}

void Traceur::reinitialiser()
{
    copies_ = 0;
    deplacements_ = 0;
}

int Traceur::copies() { return copies_; }
int Traceur::deplacements() { return deplacements_; }
