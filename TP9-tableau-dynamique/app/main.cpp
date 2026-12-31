#include "tableau_notes.hpp"
#include "traceur.hpp"
#include <cassert>
#include <chrono>
#include <iostream>
#include <utility>
#include <vector>

void partieA() {
    std::cout << "\n===== PARTIE A =====\n";

    TableauNotes a{3};
    a[0] = 12; a[1] = 15; a[2] = 9;

    TableauNotes b = a;
    b[0] = 20;
    assert(a[0] == 12);

    TableauNotes c{1};
    c = a;
    assert(c.taille() == 3 && c[2] == 9);

    c = c;
    assert(c.taille() == 3);

    TableauNotes d = std::move(c);
    assert(d.taille() == 3 && c.taille() == 0);

    d = std::move(d);
    assert(d.taille() == 3);

    TableauNotes e{2};
    e = std::move(b);
    assert(e.taille() == 3 && b.taille() == 0);

    std::vector<TableauNotes> v;
    for (int i = 0; i < 100; ++i)
        v.push_back(TableauNotes{50});

    assert(v.size() == 100);
    std::cout << "Toutes les assertions sont validees.\n";
}

void partieC() {
    std::cout << "\n===== PARTIE C : PERFORMANCES =====\n";

    constexpr int n = 1000;
    constexpr std::size_t taille = 10000;

    auto debut = std::chrono::steady_clock::now();
    std::vector<TableauNotes> v;

    for (int i = 0; i < n; ++i)
        v.emplace_back(taille);

    auto fin = std::chrono::steady_clock::now();

    std::cout << "TableauNotes : "
              << std::chrono::duration_cast<std::chrono::milliseconds>(
                     fin - debut).count() << " ms\n";

    debut = std::chrono::steady_clock::now();
    std::vector<std::vector<double>> standard;

    for (int i = 0; i < n; ++i)
        standard.emplace_back(taille);

    fin = std::chrono::steady_clock::now();

    std::cout << "std::vector : "
              << std::chrono::duration_cast<std::chrono::milliseconds>(
                     fin - debut).count() << " ms\n";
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
    Traceur::reinitialiser();
    f();
    std::cout << "Copies : " << Traceur::copies()
              << " | Deplacements : " << Traceur::deplacements()
              << '\n';
}

int main() {
    partieA();
    partieC();

    std::cout << "\n===== PARTIE D : TRACEUR =====\n";
    tester("push_back sans reserve", v1);
    tester("push_back avec reserve", v2);
    tester("emplace_back sans reserve", v3);
    tester("emplace_back avec reserve", v4);

    std::cout << "\n===== FIN DU TP9 =====\n";
    return 0;
}
