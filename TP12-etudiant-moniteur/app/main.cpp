#include <iostream>
#include <string>
#include <optional>
#include <utility>

class Personne {
public:
    explicit Personne(std::string nom)
        : nom_{std::move(nom)} {}

    const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
};

struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)},
          matricule_{std::move(matricule)} {}

    void signerContrat(long long indemnite, std::string ue) {
        monitorat_ = ContratMonitorat{
            indemnite, std::move(ue)
        };
    }

    void terminerContrat() {
        monitorat_.reset();
    }

    bool estMoniteur() const {
        return monitorat_.has_value();
    }

    const std::optional<ContratMonitorat>& monitorat() const {
        return monitorat_;
    }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

int main() {
    Etudiant e{"Garba", "UIN-2026-042"};

    std::cout << "Etudiant : " << e.nom() << "\n";

    e.signerContrat(45000, "INF201");

    if (e.estMoniteur()) {
        std::cout << "Statut : Moniteur\n";
        std::cout << "Indemnite : "
                  << e.monitorat()->indemnite << " F\n";
        std::cout << "UE encadree : "
                  << e.monitorat()->ueEncadree << "\n";
    }

    e.terminerContrat();

    std::cout << "Apres fin du contrat : "
              << (e.estMoniteur() ? "Moniteur" : "Etudiant")
              << "\n";

    return 0;
}
