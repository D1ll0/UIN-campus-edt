#include "uincampus/salles/Salle.hpp"
#include <stdexcept>

namespace uin::salles {
Salle::Salle(std::string code, std::string batiment, int capacite, bool projecteur, bool postes)
    : code_(code), batiment_(batiment), capacite_(capacite), projecteur_(projecteur), postes_(postes) {
    if (code.empty() || batiment.empty() || capacite <= 0)
        throw std::invalid_argument("salle invalide");
}
}
