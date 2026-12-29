#include <print>
#include <vector>

#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/version.hpp"

int main()
{
    std::println("UIN-Campus — Système de gestion académique");
    std::println("Version {}", uin::version());

    const std::vector<double> notes{12.5, 8.0, 15.0};
    const double moy = uin::arrondir(uin::moyenne(notes), 2);
    std::println("Moyenne {:.2f} : {}", moy, uin::libelle(uin::mentionPour(moy)));
}
