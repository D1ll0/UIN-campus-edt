#ifndef CARTE_CAMPUS_HPP
#define CARTE_CAMPUS_HPP

#include <cstdint>
#include <string>
#include <vector>

enum class TypeOperation {
    Recharge,
    Paiement
};

struct Operation {
    TypeOperation type;
    std::int64_t montant;
    std::string libelle;
    std::int64_t soldeApres;
};

class CarteCampus {
private:
    std::string numero;
    std::string matriculeTitulaire;
    std::int64_t solde;
    bool estBloquee;
    std::vector<Operation> operations;

    void verifierOperationPossible(std::int64_t montant) const;

public:
    CarteCampus(const std::string& numero,
                const std::string& matricule,
                std::int64_t soldeInitial = 0);

    const std::string& getNumero() const;
    const std::string& getMatriculeTitulaire() const;
    std::int64_t getSolde() const;
    bool estBloqueeCarte() const;

    void recharger(std::int64_t montant);
    bool payer(std::int64_t montant, const std::string& libelle);

    void bloquer();
    void debloquer();

    const std::vector<Operation>& historique() const;
};

#endif
