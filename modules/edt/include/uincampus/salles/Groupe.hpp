#pragma once
#include <string>

namespace uin::salles {
// Role : un groupe d'etudiants. Invariant : code non vide, effectif > 0.
class Groupe {
public:
    Groupe(std::string code, int effectif);
    const std::string& code() const { return code_; }
    int effectif() const { return effectif_; }
private:
    std::string code_;
    int effectif_;
};
}
