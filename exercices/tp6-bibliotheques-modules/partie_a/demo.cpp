#include <iostream>
#include <vector>

#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"

int main()
{
    const std::vector<double> notes{12.5, 8.0, 15.0};
    const double moy = uin::arrondir(uin::moyenne(notes), 2);
    std::cout << "Moyenne " << moy << " : " << uin::libelle(uin::mentionPour(moy)) << '\n';
}
