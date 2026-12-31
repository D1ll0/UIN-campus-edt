#include "carte_campus.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

CarteCampus::CarteCampus(const std::string& numero,
                         const std::string& matricule,
                         std::int64_t soldeInitial)
    : numero(numero),
      matriculeTitulaire(matricule),
      solde(soldeInitial),
      estBloquee(false) {

    if (this->numero.empty()) {
        throw std::invalid_argument("Le numero de carte est obligatoire.");
    }

    if (this->matriculeTitulaire.empty()) {
        throw std::invalid_argument("Le matricule est obligatoire.");
    }

    if (soldeInitial < 0) {
        throw std::invalid_argument("Le solde initial ne peut pas etre negatif.");
    }
}

const std::string& CarteCampus::getNumero() const {
    return numero;
}

const std::string& CarteCampus::getMatriculeTitulaire() const {
    return matriculeTitulaire;
}

std::int64_t CarteCampus::getSolde() const {
    return solde;
}

bool CarteCampus::estBloqueeCarte() const {
    return estBloquee;
}

void CarteCampus::verifierOperationPossible(std::int64_t montant) const {
    if (estBloquee) {
        throw std::logic_error("La carte est bloquee.");
    }

    if (montant <= 0) {
        throw std::invalid_argument("Le montant doit etre strictement positif.");
    }
}

void CarteCampus::recharger(std::int64_t montant) {
    verifierOperationPossible(montant);

    if (montant > std::numeric_limits<std::int64_t>::max() - solde) {
        throw std::overflow_error("Depassement du solde maximum.");
    }

    solde += montant;

    operations.push_back({
        TypeOperation::Recharge,
        montant,
        "Recharge",
        solde
    });
}

bool CarteCampus::payer(std::int64_t montant, const std::string& libelle) {
    verifierOperationPossible(montant);

    if (montant > solde) {
        return false;
    }

    solde -= montant;

    operations.push_back({
        TypeOperation::Paiement,
        montant,
        libelle,
        solde
    });

    return true;
}

void CarteCampus::bloquer() {
    estBloquee = true;
}

void CarteCampus::debloquer() {
    estBloquee = false;
}

const std::vector<Operation>& CarteCampus::historique() const {
    return operations;
}
