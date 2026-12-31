#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <expected>
#include <stdexcept>
#include <algorithm>

struct SaisieNote {
    std::string matricule;
    std::string codeUE;
    double note;
};

std::expected<SaisieNote, std::string>
analyserLigne(std::string_view ligne) {
    auto p1 = ligne.find(';');
    auto p2 = ligne.find(';', p1 == ligne.npos ? p1 : p1 + 1);

    if (p1 == ligne.npos || p2 == ligne.npos ||
        ligne.find(';', p2 + 1) != ligne.npos) {
        return std::unexpected("Format incorrect");
    }

    std::string matricule(ligne.substr(0, p1));
    std::string codeUE(ligne.substr(p1 + 1, p2 - p1 - 1));
    std::string texteNote(ligne.substr(p2 + 1));

    if (matricule.empty() || codeUE.empty() || texteNote.empty()) {
        return std::unexpected("Champ vide");
    }

    std::replace(texteNote.begin(), texteNote.end(), ',', '.');

    double note;
    try {
        std::size_t position = 0;
        note = std::stod(texteNote, &position);

        if (position != texteNote.size()) {
            return std::unexpected("Note non numerique");
        }
    } catch (...) {
        return std::unexpected("Note non numerique");
    }

    if (note < 0 || note > 20) {
        return std::unexpected("Note hors de [0,20]");
    }

    return SaisieNote{matricule, codeUE, note};
}

class ImportInvalide : public std::runtime_error {
public:
    explicit ImportInvalide(const std::vector<std::string>& erreurs)
        : std::runtime_error(construireMessage(erreurs)) {}

private:
    static std::string construireMessage(
        const std::vector<std::string>& erreurs) {
        std::string message = "Erreurs d'importation :\n";

        for (const auto& erreur : erreurs) {
            message += "- " + erreur + "\n";
        }

        return message;
    }
};

class Carnet {
private:
    std::vector<SaisieNote> notes_;

public:
    void importer(const std::vector<std::string>& lignes) {
        std::vector<SaisieNote> temporaires;
        std::vector<std::string> erreurs;

        for (std::size_t i = 0; i < lignes.size(); ++i) {
            auto resultat = analyserLigne(lignes[i]);

            if (resultat) {
                temporaires.push_back(*resultat);
            } else {
                erreurs.push_back(
                    "Ligne " + std::to_string(i + 1) +
                    " : " + resultat.error());
            }
        }

        if (!erreurs.empty()) {
            throw ImportInvalide(erreurs);
        }

        auto candidat = notes_;
        candidat.insert(
            candidat.end(),
            temporaires.begin(),
            temporaires.end());

        notes_.swap(candidat);
    }

    void afficher() const {
        for (const auto& note : notes_) {
            std::cout << note.matricule << " | "
                      << note.codeUE << " | "
                      << note.note << "/20\n";
        }
    }

    std::size_t taille() const {
        return notes_.size();
    }
};

int main() {
    Carnet carnet;

    std::cout << "=== IMPORT VALIDE ===\n";

    std::vector<std::string> bonnesLignes = {
        "UIN001;INF201;14,5",
        "UIN002;MAT202;18",
        "UIN003;INF203;12"
    };

    try {
        carnet.importer(bonnesLignes);
        carnet.afficher();
        std::cout << "Notes importees : "
                  << carnet.taille() << "\n";
    } catch (const ImportInvalide& e) {
        std::cout << e.what();
    }

    std::cout << "\n=== IMPORT AVEC ERREURS ===\n";

    std::vector<std::string> mauvaisesLignes = {
        "UIN004;INF201;25",
        "UIN005;MAT202;abc",
        "UIN006;INF203;15"
    };

    try {
        carnet.importer(mauvaisesLignes);
    } catch (const ImportInvalide& e) {
        std::cout << e.what();
    }

    std::cout << "Nombre de notes apres erreur : "
              << carnet.taille() << "\n";

    return 0;
}
