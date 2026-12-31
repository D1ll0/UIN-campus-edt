#ifndef TRACEUR_HPP
#define TRACEUR_HPP

#include <string>

class Traceur {
public:
    explicit Traceur(std::string nom);
    Traceur(const Traceur& autre);
    Traceur(Traceur&& autre) noexcept;
    ~Traceur();

    static void reinitialiser();
    static int copies();
    static int deplacements();

private:
    std::string nom_;
    inline static int copies_{0};
    inline static int deplacements_{0};
};

#endif
