#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct NoteCsv {
    std::string matricule;
    std::string nom;
    std::string codeUE;
    double note;
};

struct ResultatLecture {
    std::vector<NoteCsv> notes;
    std::vector<std::string> erreurs;
};

std::string champCsv(const std::string& texte) {
    if (texte.find_first_of(";\"\r\n") == std::string::npos)
        return texte;

    std::string resultat = "\"";
    for (char c : texte) {
        if (c == '"') resultat += "\"\"";
        else resultat += c;
    }
    return resultat + "\"";
}

void ecrireCsv(const fs::path& chemin,
               const std::vector<NoteCsv>& notes) {
    fs::path temporaire = chemin;
    temporaire += ".tmp";

    std::ofstream fichier(temporaire, std::ios::binary);
    if (!fichier)
        throw std::runtime_error("Erreur de creation du fichier");

    fichier << "\xEF\xBB\xBF";
    fichier << "matricule;nom;ue;note\n";

    for (const auto& n : notes) {
        std::ostringstream valeur;
        valeur.imbue(std::locale::classic());
        valeur << std::setprecision(15) << n.note;

        std::string note = valeur.str();
        std::replace(note.begin(), note.end(), '.', ',');

        fichier << champCsv(n.matricule) << ";"
                << champCsv(n.nom) << ";"
                << champCsv(n.codeUE) << ";"
                << note << "\n";
    }

    fichier.close();
    if (!fichier)
        throw std::runtime_error("Erreur d'ecriture");

    std::error_code erreur;
    fs::rename(temporaire, chemin, erreur);
    if (erreur) {
        fs::remove(temporaire);
        throw std::runtime_error(erreur.message());
    }
}
std::vector<std::string> decouper(const std::string& ligne) {
    std::vector<std::string> champs;
    std::string champ;
    bool guillemets = false;

    for (std::size_t i = 0; i < ligne.size(); ++i) {
        char c = ligne[i];

        if (c == '"') {
            if (guillemets && i + 1 < ligne.size()
                && ligne[i + 1] == '"') {
                champ += '"';
                ++i;
            } else {
                guillemets = !guillemets;
            }
        } else if (c == ';' && !guillemets) {
            champs.push_back(champ);
            champ.clear();
        } else {
            champ += c;
        }
    }

    if (guillemets)
        throw std::runtime_error("Guillemets non fermes");

    champs.push_back(champ);
    return champs;
}

ResultatLecture lireCsv(const fs::path& chemin) {
    std::ifstream fichier(chemin, std::ios::binary);
    if (!fichier)
        throw std::runtime_error("Impossible d'ouvrir le CSV");

    ResultatLecture resultat;
    std::string ligne;

    if (!std::getline(fichier, ligne))
        throw std::runtime_error("Fichier vide");

    if (ligne.starts_with("\xEF\xBB\xBF"))
        ligne.erase(0, 3);

    if (!ligne.empty() && ligne.back() == '\r')
        ligne.pop_back();

    if (ligne != "matricule;nom;ue;note")
        throw std::runtime_error("En-tete incorrect");

    int numero = 1;

    while (std::getline(fichier, ligne)) {
        ++numero;

        if (!ligne.empty() && ligne.back() == '\r')
            ligne.pop_back();

        try {
            auto champs = decouper(ligne);

            if (champs.size() != 4)
                throw std::runtime_error("4 champs attendus");

            std::string texte = champs[3];
            std::replace(texte.begin(), texte.end(), ',', '.');

            std::size_t position = 0;
            double note = std::stod(texte, &position);

            if (position != texte.size())
                throw std::runtime_error("Note illisible");

            if (!std::isfinite(note) || note < 0 || note > 20)
                throw std::runtime_error("Note hors bareme");

            resultat.notes.push_back({
                champs[0], champs[1], champs[2], note
            });

        } catch (const std::exception& e) {
            resultat.erreurs.push_back(
                "Ligne " + std::to_string(numero) + " : " + e.what());
        }
    }

    return resultat;
}

int main() {
    try {
        std::vector<NoteCsv> notes = {
            {"UIN001", "Amadou", "INF201", 15.5},
            {"UIN002", "Moussa; Ali", "MAT202", 17},
            {"UIN003", "Garba", "INF203", 12.5}
        };

        ecrireCsv("notes.csv", notes);
        std::cout << "Trois notes exportees.\n";

        {
            std::ofstream ajout("notes.csv", std::ios::app);
            ajout << "UIN004;Issa;INF201;25\n";
            ajout << "UIN005;Aminou;INF202;abc\n";
            ajout << "UIN006;Fatima;INF203\n";
        }

        ResultatLecture resultat = lireCsv("notes.csv");

        std::cout << "\nNotes valides :\n";
        for (const auto& n : resultat.notes) {
            std::cout << n.matricule << " | "
                      << n.nom << " | "
                      << n.codeUE << " | "
                      << n.note << "/20\n";
        }

        std::cout << "\nNombre de notes valides : "
                  << resultat.notes.size() << "\n";

        std::cout << "\nRapport des erreurs :\n";
        for (const auto& erreur : resultat.erreurs)
            std::cout << erreur << "\n";

        std::cout << "Nombre d'erreurs : "
                  << resultat.erreurs.size() << "\n";

    } catch (const std::exception& e) {
        std::cerr << "ERREUR : " << e.what() << "\n";
        return 1;
    }

    return 0;
}
