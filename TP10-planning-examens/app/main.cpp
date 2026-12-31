#include "examen.hpp"

#include <iostream>
#include <vector>
#include <exception>

int main() {
    std::vector<Examen> examens;

    auto tenter = [&examens](std::string code,
                             std::string salle,
                             Examen::Creneau c) {
        try {
            examens.push_back(
                Examen::planifier(code, salle, c)
            );
            std::cout << "Planifie : " << code
                      << " dans " << salle << '\n';
        } catch (const std::exception& e) {
            std::cout << "Refuse : " << code
                      << " - " << e.what() << '\n';
        }
    };

    tenter("INF201", "Amphi A", {1, 8 * 60, 120});
    tenter("INF203", "Amphi A", {1, 9 * 60, 90});
    tenter("MAT201", "Salle 12", {1, 9 * 60, 90});
    tenter("PHY201", "Salle 12", {7, 9 * 60, 90});
    tenter("ANG201", "Salle 12", {2, 18 * 60, 120});

    std::cout << "\nExamens planifies : "
              << Examen::nombrePlanifies() << '\n';

    std::cout << "\nRecherche des conflits :\n";

    bool conflitTrouve = false;

    for (std::size_t i = 0; i < examens.size(); ++i) {
        for (std::size_t j = i + 1; j < examens.size(); ++j) {
            if (seChevauchent(examens[i], examens[j])) {
                conflitTrouve = true;
                std::cout << "Conflit dans "
                          << examens[i].salle() << " : "
                          << examens[i].codeUE() << " et "
                          << examens[j].codeUE() << '\n';
            }
        }
    }

    if (!conflitTrouve) {
        std::cout << "Aucun conflit.\n";
    }

    return 0;
}
