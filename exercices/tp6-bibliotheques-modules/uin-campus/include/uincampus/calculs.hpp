#pragma once
#include <vector>

#include "uincampus/regles.hpp"

namespace uin {

[[nodiscard]] double arrondir(double valeur, int decimales);
[[nodiscard]] double moyenne(const std::vector<double>& notes);
[[nodiscard]] double ecartType(const std::vector<double>& notes);

} // namespace uin
