#pragma once
#include <string>
#include <string_view>
namespace uin {
/// État civil commun à toutes les personnes (agrégat).
struct EtatCivil {
    std::string nom;
    std::string prenom;
};
/// Classe de base de toutes les personnes de l'université.
/// Invariants : nom et prénom non vides.
/// Ne s'instancie pas seule : constructeurs et destructeur protégés (Core Guidelines C. 35).
class Personne {
  public:
    virtual ~Personne() = default; // public et virtuel (C.35)
    [[nodiscard]] const std::string &nom() const {
        return etatCivil_.nom;
    }
    [[nodiscard]] const std::string &prenom() const {
        return etatCivil_.prenom;
    }

    /// « Prénom Nom »; les classes dérivées peuvent ajouter un titre.
    [[nodiscard]] virtual std::string nomComplet() const;
    [[nodiscard]] virtual std::string_view statut() const = 0;

  protected:
    /// @throws std::invalid_argument si le nom ou le prénom est vide
    explicit Personne(EtatCivil etatCivil);

    Personne(const Personne &) = default; // protégés : pas de découpage
    Personne &operator=(const Personne &) = default;
    Personne(Personne &&) noexcept = default;
    Personne &operator=(Personne &&) noexcept = default;

    /// Utilitaire pour les classes dérivées.
    /// @throws std::invalid_argument si la valeur est vide ou ne contient que des espaces
    static void verifierNonVide(std::string_view valeur, std::string_view description);

  private:
    EtatCivil etatCivil_;
};

} // namespace uin