#include "uincampus/salles/Groupe.hpp"
#include <stdexcept>

namespace uin::salles {
Groupe::Groupe(std::string code, int effectif) : code_(code), effectif_(effectif) {
    if (code.empty() || effectif <= 0) throw std::invalid_argument("groupe invalide");
}
}
