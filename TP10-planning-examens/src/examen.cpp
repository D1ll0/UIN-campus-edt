#include "examen.hpp"

#include <stdexcept>
#include <utility>

int Examen::nombrePlanifies_ = 0;

int Examen::Creneau::fin() const noexcept {
    return debutMinutes + dureeMinutes;
}

Examen::Examen(std::string codeUE, std::string salle, Creneau creneau)
    : codeUE_(std::move(codeUE)),
      salle_(std::move(salle)),
      creneau_(creneau) {}

Examen Examen::planifier(std::string codeUE,
                         std::string salle,
                         Creneau creneau) {
    if (codeUE.empty() || salle.empty()) {
        throw std::invalid_argument("Code UE et salle obligatoires");
    }

    if (creneau.jour < 1 || creneau.jour > 6) {
        throw std::invalid_argument("Jour attendu entre 1 et 6");
    }

    if (creneau.debutMinutes < 7 * 60 ||
        creneau.debutMinutes > 17 * 60) {
        throw std::invalid_argument("Debut attendu entre 7h et 17h");
    }

    if (creneau.dureeMinutes < 30 ||
        creneau.dureeMinutes > 4 * 60) {
        throw std::invalid_argument("Duree attendue entre 30 minutes et 4 heures");
    }

    if (creneau.fin() > 19 * 60) {
        throw std::invalid_argument("L'examen doit finir au plus tard a 19h");
    }

    ++nombrePlanifies_;
    return Examen(std::move(codeUE), std::move(salle), creneau);
}

int Examen::nombrePlanifies() noexcept {
    return nombrePlanifies_;
}

const std::string& Examen::codeUE() const noexcept {
    return codeUE_;
}

const std::string& Examen::salle() const noexcept {
    return salle_;
}

const Examen::Creneau& Examen::creneau() const noexcept {
    return creneau_;
}

bool seChevauchent(const Examen& a, const Examen& b) {
    const auto& x = a.creneau();
    const auto& y = b.creneau();

    return a.salle() == b.salle()
        && x.jour == y.jour
        && x.debutMinutes < y.fin()
        && y.debutMinutes < x.fin();
}
