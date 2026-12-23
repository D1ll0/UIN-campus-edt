#pragma once
#include <stdexcept>
#include <string>

namespace uin::salles {
// Role : un groupe d'etudiants. Invariant : code non vide, effectif > 0.
class Groupe {
public:
    Groupe(std::string code, int effectif) : code_(code), effectif_(effectif) {
        if (code.empty() || effectif <= 0) throw std::invalid_argument("groupe invalide");
    }
    const std::string& code() const { return code_; }
    int effectif() const { return effectif_; }
private:
    std::string code_;
    int effectif_;
};
}
