#include "uincampus/saisie.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace uin {

double lireNote(std::string_view invite)
{
    while (true) {
        std::cout << invite;
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            return noteMin;
        }
        for (char& c : ligne) {
            if (c == ',') {
                c = '.';
            }
        }
        std::istringstream flux{ligne};
        double note{};
        char reste{};
        if (!(flux >> note) || (flux >> reste)) {
            std::cout << "    Saisie invalide.\n";
        } else if (!estNoteValide(note)) {
            std::cout << "    La note doit être comprise entre 0 et 20.\n";
        } else {
            return note;
        }
    }
}

} // namespace uin
