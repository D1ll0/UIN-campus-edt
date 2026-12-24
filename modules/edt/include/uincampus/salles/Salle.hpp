#pragma once
#include <stdexcept>
#include <string>

namespace uin::salles {
// Role : une salle du campus. Invariant : code et batiment non vides, capacite > 0.
class Salle {
public:
    Salle(std::string code, std::string batiment, int capacite, bool projecteur, bool postes)
        : code_(code), batiment_(batiment), capacite_(capacite), projecteur_(projecteur), postes_(postes) {
        if (code.empty() || batiment.empty() || capacite <= 0)
            throw std::invalid_argument("salle invalide");
    }
    const std::string& code() const { return code_; }
    const std::string& batiment() const { return batiment_; }
    int capacite() const { return capacite_; }
    bool projecteur() const { return projecteur_; }
    bool postes() const { return postes_; }
    bool accepte(int effectif) const {return effectif <= capacite_;}
    bool convientPourTp(int effectif) const {
        return postes_ && accepte(effectif); 
    }
private:
    std::string code_, batiment_;
    int capacite_;
    bool projecteur_, postes_;
};
}
