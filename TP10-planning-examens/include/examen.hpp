#ifndef EXAMEN_HPP
#define EXAMEN_HPP

#include <string>

class Examen {
public:
    struct Creneau {
        int jour;
        int debutMinutes;
        int dureeMinutes;

        int fin() const noexcept;
    };

    static Examen planifier(std::string codeUE,
                            std::string salle,
                            Creneau creneau);

    static int nombrePlanifies() noexcept;

    const std::string& codeUE() const noexcept;
    const std::string& salle() const noexcept;
    const Creneau& creneau() const noexcept;

private:
    std::string codeUE_;
    std::string salle_;
    Creneau creneau_;

    static int nombrePlanifies_;

    Examen(std::string codeUE, std::string salle, Creneau creneau);
};

bool seChevauchent(const Examen& a, const Examen& b);

#endif
