#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

class Departement;

class Enseignant {
public:
    explicit Enseignant(std::string nom)
        : nom_{std::move(nom)} {}

    ~Enseignant() {
        std::cout << "Depart de " << nom_ << "\n";
    }

    const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
};

class Filiere {
public:
    Filiere(std::string nom,
            std::weak_ptr<Departement> departement,
            std::weak_ptr<Enseignant> responsable)
        : nom_{std::move(nom)},
          departement_{std::move(departement)},
          responsable_{std::move(responsable)} {}

    void afficher() const;

private:
    std::string nom_;
    std::weak_ptr<Departement> departement_;
    std::weak_ptr<Enseignant> responsable_;
};

class Departement :
    public std::enable_shared_from_this<Departement> {

public:
    static std::shared_ptr<Departement> creer(std::string nom) {
        return std::shared_ptr<Departement>(
            new Departement(std::move(nom)));
    }

    const std::string& nom() const {
        return nom_;
    }

    void ajouterEnseignant(std::string nom) {
        enseignants_.push_back(
            std::make_shared<Enseignant>(std::move(nom)));
    }

    void ajouterFiliere(std::string nom,
                        const std::string& responsable) {
        auto prof = std::find_if(
            enseignants_.begin(), enseignants_.end(),
            [&](const auto& e) {
                return e->nom() == responsable;
            });

        if (prof == enseignants_.end()) {
            std::cout << "Enseignant introuvable\n";
            return;
        }

        filieres_.push_back(
            std::make_unique<Filiere>(
                std::move(nom), weak_from_this(), *prof));
    }

    void afficherFilieres() const {
        for (const auto& f : filieres_) {
            f->afficher();
            std::cout << "----------------\n";
        }
    }

    void retirerEnseignant(const std::string& nom) {
        enseignants_.erase(
            std::remove_if(
                enseignants_.begin(), enseignants_.end(),
                [&](const auto& e) {
                    return e->nom() == nom;
                }),
            enseignants_.end());
    }

private:
    explicit Departement(std::string nom)
        : nom_{std::move(nom)} {}

    std::string nom_;
    std::vector<std::shared_ptr<Enseignant>> enseignants_;
    std::vector<std::unique_ptr<Filiere>> filieres_;
};

void Filiere::afficher() const {
    std::cout << "Filiere : " << nom_ << "\n";

    if (auto dep = departement_.lock()) {
        std::cout << "Departement : " << dep->nom() << "\n";
    }

    if (auto prof = responsable_.lock()) {
        std::cout << "Responsable : " << prof->nom() << "\n";
    } else {
        std::cout << "Responsable : poste vacant\n";
    }
}

int main() {
    auto dep = Departement::creer("Informatique");

    dep->ajouterEnseignant("Garba");
    dep->ajouterEnseignant("Moussa");

    dep->ajouterFiliere("Genie logiciel", "Garba");
    dep->ajouterFiliere("Reseaux", "Moussa");

    std::cout << "=== AVANT LE DEPART ===\n";
    dep->afficherFilieres();

    dep->retirerEnseignant("Garba");

    std::cout << "\n=== APRES LE DEPART DE GARBA ===\n";
    dep->afficherFilieres();

    return 0;
}
