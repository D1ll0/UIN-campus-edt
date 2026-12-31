#include "carte_campus.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        CarteCampus carte("CARTE001", "ETU2026001");

        std::cout << "===== CARTE DE CAMPUS =====\n";
        std::cout << "Numero : " << carte.getNumero() << '\n';
        std::cout << "Matricule : " << carte.getMatriculeTitulaire() << '\n';

        carte.recharger(5000);
        std::cout << "\nRecharge de 5000 FCFA effectuee.\n";

        if (carte.payer(1500, "Cafeteria")) {
            std::cout << "Paiement de 1500 FCFA accepte.\n";
        }

        if (!carte.payer(4000, "Reprographie")) {
            std::cout << "Paiement de 4000 FCFA refuse : solde insuffisant.\n";
        }

        std::cout << "Solde actuel : " << carte.getSolde() << " FCFA\n";

        std::cout << "\n===== HISTORIQUE =====\n";

        for (const Operation& operation : carte.historique()) {
            std::cout << (operation.type == TypeOperation::Recharge
                              ? "Recharge" : "Paiement");

            std::cout << " | Montant : " << operation.montant
                      << " FCFA | " << operation.libelle
                      << " | Solde apres : " << operation.soldeApres
                      << " FCFA\n";
        }

        carte.bloquer();
        std::cout << "\nCarte bloquee.\n";

        carte.recharger(1000);

    } catch (const std::exception& erreur) {
        std::cout << "\nErreur : " << erreur.what() << '\n';
    }

    return 0;
}
