#pragma once
#include <ostream>

namespace uin::salles {
enum class Jour { Lundi, Mardi, Mercredi, Jeudi, Vendredi, Samedi };

// Role : un horaire. Invariant : 0 <= debut < fin <= 24.
class Creneau {
public:
    Creneau(Jour jour, int debut, int fin);
    bool chevauche(const Creneau& autre) const;
    Jour jour() const { return jour_; }
    int debut() const { return debut_; }
    int fin() const { return fin_; }
    bool operator==(const Creneau&) const = default;
    bool operator<(const Creneau& autre) const;
private:
    Jour jour_;
    int debut_, fin_;
};
std::ostream& operator<<(std::ostream& os, const Creneau& c);
}
