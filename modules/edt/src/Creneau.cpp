#include "uincampus/salles/Creneau.hpp"
#include <stdexcept>

namespace uin::salles {
Creneau::Creneau(Jour jour, int debut, int fin) : jour_(jour), debut_(debut), fin_(fin) {
    if (debut < 0 || fin > 24 || debut >= fin) throw std::invalid_argument("creneau invalide");
}
bool Creneau::chevauche(const Creneau& a) const {
    return jour_ == a.jour_ && debut_ < a.fin_ && a.debut_ < fin_;
}
bool Creneau::operator<(const Creneau& a) const {
    return jour_ != a.jour_ ? jour_ < a.jour_ : debut_ < a.debut_;
}
std::ostream& operator<<(std::ostream& os, const Creneau& c) {
    const char* noms[] = {"Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi"};
    return os << noms[static_cast<int>(c.jour())] << ' ' << c.debut() << "h-" << c.fin() << 'h';
}
}
