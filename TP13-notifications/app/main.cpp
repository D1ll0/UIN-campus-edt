#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <memory>
#include <stdexcept>
#include <algorithm>

class Notificateur {
public:
    virtual ~Notificateur() = default;

    void envoyer(std::string_view destinataire, std::string_view message) {
        if (message.empty())
            throw std::invalid_argument("Message vide");

        if (!destinataireValide(destinataire))
            throw std::invalid_argument("Destinataire invalide pour " +
                                        std::string(canal()));

        transmettre(destinataire, message);
        ++nombreEnvois_;
    }

    int nombreEnvois() const {
        return nombreEnvois_;
    }

    virtual std::string_view canal() const = 0;

private:
    virtual bool destinataireValide(std::string_view) const = 0;
    virtual void transmettre(std::string_view, std::string_view) = 0;

    int nombreEnvois_{0};
};

class AvecAccuseReception {
public:
    virtual ~AvecAccuseReception() = default;
    virtual bool accuseRecu(std::string_view destinataire) const = 0;
};

class NotificateurSMS : public Notificateur {
public:
    std::string_view canal() const override {
        return "SMS";
    }

private:
    bool destinataireValide(std::string_view numero) const override {
        return numero.size() == 12 &&
               numero.starts_with("+227") &&
               std::all_of(numero.begin() + 4, numero.end(),
                           [](char c) { return c >= '0' && c <= '9'; });
    }

    void transmettre(std::string_view numero,
                     std::string_view message) override {
        std::cout << "[SMS -> " << numero << "] "
                  << message.substr(0, 160) << "\n";
    }
};

class NotificateurCourriel : public Notificateur,
                             public AvecAccuseReception {
public:
    std::string_view canal() const override {
        return "Courriel";
    }

    bool accuseRecu(std::string_view adresse) const override {
        return adresse == dernierDestinataire_;
    }

private:
    bool destinataireValide(std::string_view adresse) const override {
        auto arobase = adresse.find('@');

        return arobase != std::string_view::npos &&
               arobase > 0 &&
               adresse.find('.', arobase) != std::string_view::npos;
    }

    void transmettre(std::string_view adresse,
                     std::string_view message) override {
        std::cout << "[Courriel -> " << adresse << "] "
                  << message << "\n";
        dernierDestinataire_ = adresse;
    }

    std::string dernierDestinataire_;
};

int main() {
    std::vector<std::unique_ptr<Notificateur>> canaux;

    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());

    std::string message =
        "UIN : les resultats du semestre 1 sont disponibles sur votre espace.";

    auto tenter = [&](Notificateur& n, std::string_view destinataire) {
        try {
            n.envoyer(destinataire, message);
        } catch (const std::exception& e) {
            std::cout << "Echec : " << e.what() << "\n";
        }
    };

    tenter(*canaux[0], "+22790123456");
    tenter(*canaux[0], "90123456");

    tenter(*canaux[1], "a.moussa@etudiant.uin.ne");
    tenter(*canaux[1], "adresse-invalide");

    std::cout << "\nStatistiques :\n";

    for (const auto& n : canaux) {
        std::cout << n->canal() << " : "
                  << n->nombreEnvois() << " envoi(s)\n";
    }

    std::cout << "\nAccuses de reception :\n";

    for (const auto& n : canaux) {
        auto suivi = dynamic_cast<const AvecAccuseReception*>(n.get());

        if (suivi) {
            std::cout << n->canal() << " : recu = "
                      << std::boolalpha
                      << suivi->accuseRecu("a.moussa@etudiant.uin.ne")
                      << "\n";
        } else {
            std::cout << n->canal() << " : non pris en charge\n";
        }
    }

    return 0;
}
