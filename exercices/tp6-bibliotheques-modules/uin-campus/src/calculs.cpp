#include "uincampus/calculs.hpp"

#include <cmath>
#include <numeric>

namespace uin {

double arrondir(double valeur, int decimales)
{
    const double facteur = std::pow(10.0, decimales);
    return std::round(valeur * facteur) / facteur;
}

double moyenne(const std::vector<double>& notes)
{
    if (notes.empty()) {
        return 0.0;
    }
    return std::accumulate(notes.begin(), notes.end(), 0.0) / static_cast<double>(notes.size());
}

double ecartType(const std::vector<double>& notes)
{
    if (notes.empty()) {
        return 0.0;
    }
    const double m = moyenne(notes);
    double somme = 0.0;
    for (double note : notes) {
        somme += (note - m) * (note - m);
    }
    return std::sqrt(somme / static_cast<double>(notes.size()));
}

} // namespace uin
