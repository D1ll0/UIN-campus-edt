#ifndef TRACEUR_HPP
#define TRACEUR_HPP

#include <string>

class Traceur {
public:
    explicit Traceur(std::string nom);

    Traceur(const Traceur& autre);

    ~Traceur();

    static void reinitialiserCopies();
    static int nombreCopies();

private:
    std::string nom_;
    static int copies_;
};

#endif
