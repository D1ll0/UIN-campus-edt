#include <iostream>
#include <string>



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
    using Seance::Seance;
    std::string type() const override { return "TP"; }

};

int main() {
    CM c("INF201", "ENS01", "G1", "A101", Creneau(Jour::Lundi, 480,600));
    std::cout << c.type() << " " << c.ue() << "\n";
    TD t("INF201", "ENS01", "G1", "A101", Creneau(Jour::Mardi, 480, 600));
    std::cout << t.type() << "\n";
    TP p("INF201", "ENS01", "G1", "A101", Creneau(Jour::Mardi, 480, 600));
    std::cout << t.type() << "\n";
    

    return 0;
}