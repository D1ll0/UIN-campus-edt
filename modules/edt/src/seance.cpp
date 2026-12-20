#include <iostream>
#include <string>
#include <stdexcept>
#include <memory>
#include <vector>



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
private:
    Jour jour_;
    int debut_;
    int fin_;
}; 
class Seance {
public :
    Seance(std::string ue, std::string enseignant, std::string groupe, 
           std::string salle, Creneau creneau)    
        :ue_(ue), enseignant_(enseignant), groupe_(groupe), salle_(salle), creneau_(creneau) {}
    virtual ~Seance() = default;
    virtual std::string type() const = 0;
    
    std::string ue() const { return ue_;}
    std::string groupe() const { return groupe_;}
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
    

    return 0;
}