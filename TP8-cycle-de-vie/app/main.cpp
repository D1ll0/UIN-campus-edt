#include "traceur.hpp"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Salle {
    Traceur tableau_{"tableau"};
    Traceur projecteur_{"projecteur"};
public:
    Salle() { std::cout << "Salle prete\n"; }
    ~Salle() { std::cout << "Salle fermee\n"; }
};

class Fragile {
    Traceur premier_{"premier"};
    Traceur second_{"second"};
public:
    explicit Fragile(bool echouer) {
        if (echouer)
            throw std::runtime_error("echec du constructeur");
    }
    ~Fragile() { std::cout << "Corps du destructeur de Fragile\n"; }
};

void partieA() {
    std::cout << "\n===== PARTIE A =====\n";
    {
        Salle s;
        std::cout << "Cours\n";
    }
    {
        const Traceur& ref = Traceur{"prolonge"};
        (void)ref;
    }
    {
        auto p = std::make_unique<Traceur>("dynamique");
    }
}

void partieB() {
    std::cout << "\n===== PARTIE B =====\n";
    try {
        Fragile f{true};
    } catch (const std::exception& e) {
        std::cout << "Exception : " << e.what() << '\n';
    }

    try {
        Fragile f{false};
    } catch (const std::exception& e) {
        std::cout << e.what() << '\n';
    }
}

void v1() {
    std::vector<Traceur> v;
    v.push_back(Traceur{"A"});
    v.push_back(Traceur{"B"});
    v.push_back(Traceur{"C"});
}

void v2() {
    std::vector<Traceur> v;
    v.reserve(3);
    v.push_back(Traceur{"A"});
    v.push_back(Traceur{"B"});
    v.push_back(Traceur{"C"});
}

void v3() {
    std::vector<Traceur> v;
    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
}

void v4() {
    std::vector<Traceur> v;
    v.reserve(3);
    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
}

void tester(const char* nom, void (*f)()) {
    std::cout << "\n" << nom << '\n';
    Traceur::reinitialiserCopies();
    f();
    std::cout << "Copies : " << Traceur::nombreCopies() << '\n';
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "fuite") {
        Traceur* p = new Traceur("fuite");
        (void)p;
        return 0;
    }

    partieA();
    partieB();

    std::cout << "\n===== PARTIE C =====\n";
    tester("Variante 1 : push_back sans reserve", v1);
    tester("Variante 2 : push_back avec reserve", v2);
    tester("Variante 3 : emplace_back sans reserve", v3);
    tester("Variante 4 : emplace_back avec reserve", v4);

    return 0;
}
