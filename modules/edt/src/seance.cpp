#include <iostream>
#include <string>
#include <stdexcept>
#include <memory>
#include <vector>
#include <fstream>
#include <sstream>
#include <ostream>
#include "uincampus/salles/Salle.hpp"
#include <stdexcept>
#include "uincampus/salles/Groupe.hpp"
#include <unordered_map>

class ConflitException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

using Groupes = std::unordered_map<std::string, uin::salles::Groupe>;
using Salles = std::unordered_map<std::string, uin::salles::Salle>;

Groupes chargerGroupes(const std::string& chemin) {
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }

    Groupes groupes;
    std::string ligne;
    std::getline(fichier, ligne);

    while (std::getline(fichier, ligne)) {
        if (ligne.empty()) continue;

        std::stringstream ss(ligne);
        std::string code, effectifTexte;

        if (!std::getline(ss, code, ';') ||
            !std::getline(ss, effectifTexte, ';')) {
            throw std::runtime_error("Ligne groupe invalide : " + ligne);
        }

        int effectif = std::stoi(effectifTexte);

        if (!groupes.emplace(
                code, uin::salles::Groupe(code, effectif)).second) {
            throw std::runtime_error("Groupe en double : " + code);
        }
    }

    return groupes;
}

Salles chargerSalles(const std::string& chemin) {
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }

    Salles salles;
    std::string ligne;
    std::getline(fichier, ligne);

    while (std::getline(fichier, ligne)) {
        if (ligne.empty()) continue;

        std::stringstream ss(ligne);
        std::string code, batiment, capaciteTexte;
        std::string projecteurTexte, postesTexte;

        if (!std::getline(ss, code, ';') ||
            !std::getline(ss, batiment, ';') ||
            !std::getline(ss, capaciteTexte, ';') ||
            !std::getline(ss, projecteurTexte, ';') ||
            !std::getline(ss, postesTexte, ';')) {
            throw std::runtime_error("Ligne salle invalide : " + ligne);
        }

        int capacite = std::stoi(capaciteTexte);
        bool projecteur = std::stoi(projecteurTexte) != 0;
        bool postes = std::stoi(postesTexte) != 0;

        if (!salles.emplace(
                code, uin::salles::Salle(
                    code, batiment, capacite, projecteur, postes)).second) {
            throw std::runtime_error("Salle en double : " + code);
        }
    }

    return salles;
}

enum class Jour { Lundi, Mardi, Mercredi, Jeudi, Vendredi, Samedi, };

std::string deuxChiffres(int n) {
    return (n < 10 ? "0" : "") + std::to_string(n);
}

std::string heure(int minutes) {
    return deuxChiffres(minutes / 60) + ":" + deuxChiffres(minutes % 60);
}

std::string nomJour(Jour j) {
    switch (j) {
        case Jour::Lundi: return "Lundi";
        case Jour::Mardi: return "Mardi";
        case Jour::Mercredi: return "Mercredi";
        case Jour::Jeudi: return "Jeudi";
        case Jour::Vendredi: return "Vendredi";
        case Jour::Samedi: return "Samedi";
    }
    return "?";
}

int lireHeure(const std::string& texte) {
    if (texte.size() != 5 || texte[2] != ':') {
        throw std::invalid_argument("Format attendu : HH:MM");
    }
    int h = std::stoi(texte.substr(0, 2));
    int m = std::stoi(texte.substr(3, 2));
    if (h < 0 || h > 23 || m < 0 || m > 59) {
        throw std::invalid_argument("Heure hors limites");
    }
    return h * 60 + m;
}

class Creneau {
public:
    Creneau(Jour jour, int debut, int fin)
        : jour_(jour), debut_(debut), fin_(fin) {}
    
    bool chevauche(const Creneau& autre) const {
        return jour_ == autre.jour_
            && debut_ < autre.fin_
            && autre.debut_ < fin_;

    }  
    Jour  jour() const {return jour_;} 
    int debut() const { return debut_;}
    int fin() const { return fin_;}
    bool operator==(const Creneau& autre) const {
        return jour_==autre.jour_ && debut_ == autre.debut_ && fin_ == autre.fin_;
    }
    
private:
    Jour jour_;
    int debut_;
    int fin_;
}; 

std::string heure(int minutes);
std::ostream& operator<<(std::ostream& os, const Creneau& c) {
    return os << nomJour(c.jour()) << " " << heure(c.debut()) << "-" << heure(c.fin());
}

class Seance {
public :
    Seance(std::string ue, std::string enseignant, std::string groupe, 
           std::string salle, Creneau creneau)    
        :ue_(ue), enseignant_(enseignant), groupe_(groupe), salle_(salle), creneau_(creneau) {}
    virtual ~Seance() = default;
    virtual std::string type() const = 0;
    
    std::string ue() const { return ue_;}
    std::string groupe() const { return groupe_;}
    std::string enseignant() const { return enseignant_;}
    std::string salle() const { return salle_;}
    const Creneau& creneau() const { return creneau_;} 
    bool conflitSalle(const Seance& autre) const {
        return salle_ == autre.salle_ && creneau_.chevauche(autre.creneau_);
    }

    bool conflitEnseignant(const Seance& autre) const {
        return enseignant_== autre.enseignant_ && creneau_.chevauche(autre.creneau_);


    }

    bool conflitGroupe(const Seance& autre) const {
        return groupe_ == autre.groupe_ && creneau_.chevauche(autre.creneau_);
    }
    
private:
    /* data */
    std::string ue_;
    std::string enseignant_;
    std::string groupe_;
    std::string salle_;
    Creneau creneau_;
    
    
};

class CM : public Seance {
public:
    using Seance::Seance;
    std::string type() const override  {return "CM";}
};

class TD : public Seance {
public:
    using Seance::Seance;
    std::string type() const override { return "TD"; }
};

class  TP : public Seance {
public:    
    using Seance::Seance;
    std::string type() const override { return "TP"; }
};

std::string versLigneCsv( const Seance& s) {
    return s.type() + ";" + s.ue() + ";" + s.enseignant() + ";" + s.groupe()
         + ";" + s.salle()
         + ";" + std::to_string(static_cast<int>(s.creneau().jour()))
         + ";" + std::to_string(s.creneau().debut())
         + ";" + std::to_string(s.creneau().fin());
        
}
std::vector<std::string> decouper(const std::string& ligne) {
    std::vector<std::string> morceaux;
    std::istringstream flux(ligne);
    std::string morceau;
    while (std::getline(flux,morceau, ';'))
    {
        /* code */
        morceaux.push_back(morceau);
    }
    return morceaux;
}
std::unique_ptr<Seance>  depuisLigneCsv(const std::string& ligne) {
    auto p = decouper(ligne);
    if (p.size() != 8) {
        throw std::runtime_error("8 champs attendus");
    }
    Creneau c(static_cast<Jour>(std::stoi(p[5])), std::stoi(p[6]), std::stoi(p[7]));
    if (p[0] == "CM") return std::make_unique<CM>(p[1], p[2], p[3], p[4], c);
    if (p[0] == "TD") return std::make_unique<TD>(p[1], p[2], p[3], p[4], c);
    if (p[0] == "TP") return std::make_unique<TP>(p[1], p[2], p[3], p[4], c);
    throw std::runtime_error("type inconnu : " + p[0]);
}

class EmploiDuTemps {
public:
    void ajouter(std::unique_ptr<Seance> s) {
        for (const auto& existance : seances_) {
            if (existance->conflitSalle(*s)) {
                throw ConflitException("Salle deja occupee");
            }
            if (existance->conflitEnseignant(*s)) {
                throw ConflitException("Enseignant deja occupe");
            }
            if (existance->conflitGroupe(*s)) {
                throw ConflitException(" Groupe deja occupe");
            }
        }
        seances_.push_back(std::move(s));

    }   

    void ajouter(std::unique_ptr<Seance> s,
             const Groupes& groupes,
             const Salles& salles) {

    if (!s) {
        throw std::invalid_argument("Seance vide");
    }

    auto groupe = groupes.find(s->groupe());

    if (groupe == groupes.end()) {
        throw std::invalid_argument("Groupe inconnu : " + s->groupe());
    }

    auto salle = salles.find(s->salle());

    if (salle == salles.end()) {
        throw std::invalid_argument("Salle inconnue : " + s->salle());
    }

    int effectif = groupe->second.effectif();

    if (s->type() == "TP") {
        if (!salle->second.convientPourTp(effectif)) {
            throw std::invalid_argument(
                "Salle incompatible avec le TP ou effectif trop grand");
        }
    } else if (!salle->second.accepte(effectif)) {
        throw std::invalid_argument("Capacite de salle insuffisante");
    }

    ajouter(std::move(s));
}

    std::size_t taille() const { return seances_.size();  }

    void sauvegarder(const std::string& chemin) const {
        std::ofstream f(chemin);
        if (!f) {
            throw std::runtime_error("Impossible d'ouvrir le fichier");
        }
        for (const auto& s : seances_) {
            f << versLigneCsv(*s) << "\n";

        }
        
    }

    static EmploiDuTemps charger(const std::string& chemin) {
        std::ifstream f(chemin);
        if (!f) {
            throw std::runtime_error("Impossible d'ouvrir le fichier");
        }
        EmploiDuTemps edt;
        std::string ligne;
        int numero = 0;
        while (std::getline(f, ligne)) {
            ++numero;
            try {
                edt.ajouter(depuisLigneCsv(ligne));
            } catch (const std::exception& e) {
                throw std::runtime_error("Ligne " + std::to_string(numero) + " : " + e.what());
            }
        }
        return edt;
    }
   static EmploiDuTemps charger(
       const std::string& chemin,
       const Groupes& groupes,
       const Salles& salles) {

       std::ifstream f(chemin);

       if (!f) {
           throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
       }

       EmploiDuTemps edt;
       std::string ligne;
       int numero = 0;
       bool premiereLigne = true;

       while (std::getline(f, ligne)) {
           ++numero;

           if (premiereLigne) {
               premiereLigne = false;
               if (ligne == "type;ue;enseignant;groupe;salle;jour;debut;fin") {
                    continue;
               }
           }

           if (ligne.empty()) continue;

           try {
               edt.ajouter(depuisLigneCsv(ligne), groupes, salles);
           } catch (const std::exception& e) {
               throw std::runtime_error(
                    "Ligne " + std::to_string(numero) + " : " + e.what());
           }
        }

    return edt;
}






    void afficherGroupe(const std::string& groupe) const {
        for (const auto& s : seances_) {
            if (s->groupe() == groupe ) {
                std::cout << s->type() << " " << s->ue() << " "
                          << s->salle() << " " << s->creneau() << "\n"; 
            }
        }
    }

    void afficherEnseignant(const std::string& groupe) const {
        for (const auto& s : seances_) {
            if (s->enseignant() == groupe ) {
                std::cout << s->type() << " " << s->ue() << " "
                          << s->salle() << " " << s->creneau() << "\n"; 
            }
        }
    }

    void afficherSalle(const std::string& groupe) const {
        for (const auto& s : seances_) {
            if (s->salle() == groupe ) {
                std::cout << s->type() << " " << s->ue() << " "
                          << s->salle() << " " << s->creneau() << "\n"; 
            }
        }
    }

private:
    std::vector<std::unique_ptr<Seance>> seances_;
};  void cas(const std::string& nom, bool ok) {
    std::cout << (ok ? "[OK]  " : "[ECHEC] ") << nom << "\n";
}

void verifier() {
    Creneau a(Jour::Lundi, 480, 600);
    cas("creneaux adjacents : pas de chevauchement",
        !a.chevauche(Creneau(Jour::Lundi, 600, 720)));
    cas("chevauchement partiel detecte",
        a.chevauche(Creneau(Jour::Lundi, 540, 660)));

    EmploiDuTemps edt;
    edt.ajouter(std::make_unique<CM>("INF201", "ENS01", "G1", "A101", a));

    bool refuse = false;
    try {
        edt.ajouter(std::make_unique<TD>("INF202", "ENS02", "G2", "A101", Creneau(Jour::Lundi, 540, 660)));
    } catch (const ConflitException&) {
        refuse = true;
    }
    cas("conflit de salle refuse", refuse);

    refuse = false;
    try {
        edt.ajouter(std::make_unique<TD>("INF202", "ENS01", "G2", "B202", Creneau(Jour::Lundi, 540, 660)));
    } catch (const ConflitException&) {
        refuse = true;
    }
    cas("conflit d'enseignant refuse", refuse);

    edt.sauvegarder("verif.csv");
    cas("aller-retour par fichier", EmploiDuTemps::charger("verif.csv").taille() == 1);
    refuse = false;
    try {
        edt.ajouter(std::make_unique<TD>("INF202", "ENS02", "G1", "B202", Creneau(Jour::Lundi, 540, 660))); 
    } catch (const ConflitException&) {
        refuse = true;
    }
    cas("conflit de groupe refuse", refuse);
    uin::salles::Salle s("A101", "Bloc A", 50, true, false);
    cas("capacite exactement egale acceptee", s.accepte(50));
    cas("capacite depassee refusee", !s.accepte(51));
    cas("TP refuse sans postes informatiques", !s.convientPourTp(30));

    cas("lireHeure convertit 08:30 en 510", lireHeure("08:30") == 510);

    bool erreur = false;
    try {
        lireHeure("8h30");
    } catch (const std::invalid_argument&) {
    erreur = true;
    }
    cas("lireHeure refuse un format invalide", erreur);
    
    cas("lireHeure 00:00 vaut 0", lireHeure("00:00") == 0);
    cas("lireHeure 23:59 vaut 1439", lireHeure("23:59") == 1439);




}
 std::string demander(const std::string& question) {
    std::string reponse;
    std::cout << question;
    std::getline(std::cin, reponse);
    return reponse;
}
void menu(EmploiDuTemps& edt, const Groupes& groupes, const Salles& salles) {
    std::string ligne;
    while (true) {
        std::cout << "\n1. Afficher un groupe\n2. Afficher un enseignant\n"
                  << "3. Afficher une salle\n4. Ajouter une seance\n"
                  << "5. Sauvegarder\n6. Charger\n0. Quitter\nChoix : ";
        if (!std::getline(std::cin, ligne)) {
            std::cout << "\nFin de l'entree.\n";
            return;
        }
        try {
            if (ligne == "0") {
                return;
            } else if (ligne == "1") {
                edt.afficherGroupe(demander("Groupe : "));
            } else if (ligne == "2") {
                edt.afficherEnseignant(demander("Enseignant : "));
            } else if (ligne == "3") {
                edt.afficherSalle(demander("Salle : "));
            } else if (ligne == "4") {
                std::string type = demander("Type (CM/TD/TP) : ");
                std::string ue = demander("UE : ");
                std::string ens = demander("Enseignant : ");
                std::string groupe = demander("Groupe : ");
                std::string salle = demander("Salle : ");
                std::string jour = demander("Jour (0=Lundi ... 5=Samedi) : ");
                int debut = lireHeure(demander("Debut (HH:MM) : "));
                int fin = lireHeure(demander("Fin (HH:MM) : "));
                edt.ajouter(depuisLigneCsv(type + ";" + ue + ";" + ens + ";" + groupe + ";"
                    + salle + ";" + jour + ";" + std::to_string(debut) + ";" + std::to_string(fin)), groupes, salles);
                std::cout << "Seance ajoutee.\n";
            } else if (ligne == "5") {
                edt.sauvegarder("seances.csv");
                std::cout << "Sauvegarde faite.\n";
            } else if (ligne == "6") {
                edt = EmploiDuTemps::charger("seances.csv");
                std::cout << "Chargement fait.\n";
            } else {
                std::cout << "Choix invalide : tape un nombre de 0 a 6.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }
}


int main() {
    std::cout << "\n========== VERIFICATION DES TESTS ==========\n";
    verifier();

    std::cout << "\n========== LANCEMENT DE L'APPLICATION ==========\n";

    try {
        const Groupes groupes =
            chargerGroupes("modules/edt/donnees/groupes.csv");

        const Salles salles =
            chargerSalles("modules/edt/donnees/salles.csv");

        EmploiDuTemps edt = EmploiDuTemps::charger(
            "modules/edt/donnees/seances.csv",
            groupes,
            salles
        );

        std::cout << "Chargement des seances reussi.\n";

        menu(edt, groupes, salles);

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }

    return 0;
}
