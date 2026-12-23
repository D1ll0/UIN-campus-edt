#include <iostream>
#include <string>
#include <stdexcept>
#include <memory>
#include <vector>
#include <fstream>
#include <sstream>
#include <ostream>



class ConflitException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};


enum class Jour { Lundi, Mardi, Mercredi, Jeudi, Vendredi, Samedi, };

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
std::ostream& operator<<(std::ostream& os, const Creneau& c) {
    return os << "jour " << static_cast<int>(c.jour()) << "; " << c.debut() << "-" << c.fin();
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
      
private:
    std::vector<std::unique_ptr<Seance>> seances_;
};    

int main() {
    CM c("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480,600));
    std::cout << c.type() << " " << c.ue() << "\n";

    TD t("INF201", "ENS01", "G1", "A101", Creneau(Jour::Mardi, 480, 600));
    std::cout << t.type() << "\n";

    TP p("INF201", "ENS01", "G1", "A101", Creneau(Jour::Mardi, 480, 600));
    std::cout << p.type() << "\n";

    CM a("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480, 600));
    TD b("INF202", "ENS02", "G2", "A101", Creneau(Jour::Lundi, 540, 660 ));
    std::cout << a.conflitSalle(b) << "\n";
    std::cout << a.conflitEnseignant(b) <<  "\n";
    std::cout << a.conflitGroupe(b)  << "\n";
    try {
       throw ConflitException("Salle deja occupee");
    } catch (const ConflitException& e) {
    std::cout << "Erreur : " << e.what() << "\n";
    }
    EmploiDuTemps edt;
    edt.ajouter(std::make_unique<CM>("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480, 600)));
    try {
        edt.ajouter(std::make_unique<TD>("INF202", "ENS02", "G2", "A101", Creneau(Jour::Lundi, 540, 660)));
    } catch (const ConflitException& e) {
    std::cout << "Refuse : " << e.what() << "\n";
    }
    std::cout << edt.taille() << "\n";


    EmploiDuTemps edt2;
    edt2.ajouter(std::make_unique<CM>("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480, 600)));
    try {
        edt2.ajouter(std::make_unique<TD>("INF202", "ENS01", "G2", "B202", Creneau(Jour::Lundi, 540, 660)));
    } catch (const ConflitException& e) {
        std::cout << "Refuse : " << e.what() << "\n";
    }  

    EmploiDuTemps edt3;
    edt3.ajouter(std::make_unique<CM>("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480, 600)));
    try {
       edt3.ajouter(std::make_unique<TD>("INF202", "ENS02", "G1", "A201", Creneau(Jour::Lundi, 540, 660)));
    } catch (const ConflitException& e) {
        std::cout << "Refuse : " << e.what() << "\n";
    }

    EmploiDuTemps edt4;
    edt4.ajouter(std::make_unique<CM>("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480, 600)));
    try {
       edt4.ajouter(std::make_unique<TD>("INF202", "ENS02", "G2", "A202", Creneau(Jour::Mardi, 480, 600)));
    } catch (const ConflitException& e) {
        std::cout << "Refuse : " << e.what() << "\n";
    }

    EmploiDuTemps edt5;
    edt5.ajouter(std::make_unique<CM>("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480, 600)));
    try {
       edt5.ajouter(std::make_unique<TD>("INF201", "ENS02", "G2", "A202", Creneau(Jour::Mardi, 480, 600)));
    } catch (const ConflitException& e) {
        std::cout << "Refuse : " << e.what() << "\n";
    }
    CM x("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480, 600));
    std::cout << x.salle() << " " << x.creneau().debut() << "\n";

    CM y("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480,600));
    std::cout << versLigneCsv(y) << "\n";

    edt.sauvegarder("seances.csv");

    auto parts = decouper("CM; INF201; ENS01; G1; A101; 0; 480; 600");
    std::cout << parts.size() << " " << parts[1] << "\n";
    
    EmploiDuTemps relu = EmploiDuTemps::charger("seances.csv");
    std::cout << relu.taille() << "\n";

    Creneau u(Jour::Lundi, 480, 600);
    Creneau v(Jour::Lundi, 480, 600);
    std::cout << (u == v) << " " << u << "\n";



    return 0;
}