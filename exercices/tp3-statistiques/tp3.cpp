#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <iostream>
#include <numeric>
#include <print>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

enum class Mention { Ajourne, Passable, AssezBien, Bien, TresBien };

constexpr std::size_t nbMentions = 5;
constexpr int effectifMin = 1;
constexpr int effectifMax = 200;
constexpr double noteMin = 0.0;
constexpr double noteMax = 20.0;
constexpr double seuilValidation = 10.0;
constexpr double pourcent = 100.0;
constexpr std::size_t largeurTrait = 55;

constexpr std::array<double, nbMentions - 1> seuils{{seuilValidation, 12.0, 14.0, 16.0}};
constexpr std::array<std::string_view, nbMentions> libelles{
    {"Ajourné   ", "Passable  ", "Assez bien", "Bien      ", "Très bien "}};

Mention mentionPour(double note)
{
    std::size_t indice = 0;
    while (indice < seuils.size() && note >= seuils[indice]) {
        ++indice;
    }
    return static_cast<Mention>(indice);
}

bool convertir(std::string texte, double& valeur)
{
    std::ranges::replace(texte, ',', '.');
    std::istringstream flux{texte};
    double lu{};
    char reste{};
    if (!(flux >> lu) || (flux >> reste)) {
        return false;
    }
    valeur = lu;
    return true;
}

bool convertirEntier(const std::string& texte, int& valeur)
{
    std::istringstream flux{texte};
    int lu{};
    char reste{};
    if (!(flux >> lu) || (flux >> reste)) {
        return false;
    }
    valeur = lu;
    return true;
}

int lireEffectif()
{
    std::string ligne;
    while (true) {
        std::print("Nombre d'étudiants ({}-{}) : ", effectifMin, effectifMax);
        if (!std::getline(std::cin, ligne)) {
            return 0;
        }
        int valeur{};
        if (convertirEntier(ligne, valeur) && valeur >= effectifMin && valeur <= effectifMax) {
            return valeur;
        }
        std::println("Valeur invalide.");
    }
}

bool lireNote(int numero, double& note)
{
    std::string ligne;
    while (true) {
        std::print("Note de l'étudiant {} : ", numero);
        if (!std::getline(std::cin, ligne)) {
            return false;
        }
        double valeur{};
        if (convertir(ligne, valeur) && valeur >= noteMin && valeur <= noteMax) {
            note = valeur;
            return true;
        }
        std::println("Note invalide : entrez une valeur entre {} et {}.", noteMin, noteMax);
    }
}

int main()
{
    std::string nomUE;
    std::print("Nom de l'UE : ");
    if (!std::getline(std::cin, nomUE)) {
        return 1;
    }

    const int effectif = lireEffectif();
    if (effectif == 0) {
        return 1;
    }

    std::vector<double> notes;
    notes.reserve(static_cast<std::size_t>(effectif));
    for (int numero = 1; numero <= effectif; ++numero) {
        double note{};
        if (!lireNote(numero, note)) {
            return 1;
        }
        notes.push_back(note);
    }

    const double minimum = *std::ranges::min_element(notes);
    const double maximum = *std::ranges::max_element(notes);
    const double n = static_cast<double>(notes.size());
    const double moyenne = std::accumulate(notes.begin(), notes.end(), 0.0) / n;

    double sommeCarres = 0.0;
    for (double note : notes) {
        const double ecart = note - moyenne;
        sommeCarres += ecart * ecart;
    }
    const double ecartType = std::sqrt(sommeCarres / n);

    const auto admis = std::ranges::count_if(notes, [](double note) { return note >= seuilValidation; });
    const double tauxAdmis = pourcent * static_cast<double>(admis) / n;

    std::array<std::size_t, nbMentions> compteurs{};
    for (double note : notes) {
        ++compteurs[static_cast<std::size_t>(mentionPour(note))];
    }

    std::println("\nStatistiques — {} ({} étudiants)", nomUE, effectif);
    std::println("{}", std::string(largeurTrait, '-'));
    std::println("Note minimale  : {:6.2f}", minimum);
    std::println("Note maximale  : {:6.2f}", maximum);
    std::println("Moyenne        : {:6.2f}", moyenne);
    std::println("Écart-type     : {:6.2f}", ecartType);
    std::println("Admis          : {:6} ({:.1f} %)", admis, tauxAdmis);
    std::println("\nRépartition par mention");
    for (std::size_t i = 0; i < nbMentions; ++i) {
        std::println("{} {} ({})", libelles[i], std::string(compteurs[i], '*'), compteurs[i]);
    }
    return 0;
}
