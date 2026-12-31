# Conception du module Emploi du temps

## 1. Objectif
Le module permet de construire et consulter un emploi du temps
universitaire composé de séances CM, TD et TP.

## 2. Organisation des classes

### Creneau
Représente un jour, une heure de début et une heure de fin.
Les heures sont stockées en minutes depuis minuit.
La méthode chevauche détecte les chevauchements.

### Seance
Classe abstraite représentant une séance.
Elle contient l'UE, l'enseignant, le groupe, la salle et le créneau.
Les types CM, TD et TP spécialisent cette classe.

### Salle
Contient le code, le bâtiment, la capacité et les équipements.
accepte vérifie la capacité.
convientPourTp vérifie la présence de postes et la capacité.

### Groupe
Représente un groupe avec son code et son effectif.

### EmploiDuTemps
Contient les séances avec std::unique_ptr<Seance>.
Il permet :
- d'ajouter des séances ;
- de détecter les conflits ;
- de consulter par groupe, enseignant et salle ;
- de sauvegarder et charger les séances CSV ;
- de charger avec validation des salles et groupes.

Les salles et groupes sont chargés séparément et transmis
aux méthodes de validation.

## Diagramme de classes

```mermaid
classDiagram
    class Creneau {
        -Jour jour_
        -int debut_
        -int fin_
        +chevauche(Creneau) bool
        +operator==(Creneau) bool
    }

    class Seance {
        <<abstract>>
        -string ue_
        -string enseignant_
        -string groupe_
        -string salle_
        -Creneau creneau_
    }

    class CM
    class TD
    class TP

    class Salle {
        -string code_
        -string batiment_
        -int capacite_
        -bool projecteur_
        -bool postes_
        +accepte(int) bool
        +convientPourTp(int) bool
    }

    class Groupe {
        -string code_
        -int effectif_
    }

    class EmploiDuTemps {
        -vector~unique_ptr~Seance~~ seances_
        +ajouter(unique_ptr~Seance~)
        +sauvegarder(path)
        +charger(path)
        +afficherGroupe(groupe)
        +afficherEnseignant(enseignant)
        +afficherSalle(salle)
    }

    Seance <|-- CM
    Seance <|-- TD
    Seance <|-- TP
    Seance --> Creneau
    EmploiDuTemps o-- Seance
    EmploiDuTemps ..> Salle : validation
    EmploiDuTemps ..> Groupe : validation
```

## 3. Règles de gestion
- Pas de conflit dans une même salle.
- Pas de conflit pour un même enseignant.
- Pas de conflit pour un même groupe.
- La capacité de la salle doit être suffisante.
- Un TP nécessite une salle équipée de postes.
- Deux séances consécutives sont autorisées.

## 4. Données CSV
Les données initiales se trouvent dans modules/edt/donnees/ :
- groupes.csv
- salles.csv
- seances.csv

Les jours sont codés de 0 à 5, du lundi au samedi.
Les heures sont stockées en minutes depuis minuit.

## 5. Tests réalisés
13 tests internes vérifient :
1. Deux créneaux consécutifs.
2. Détection d'un chevauchement partiel.
3. Conflit de salle.
4. Conflit d'enseignant.
5. Sauvegarde et rechargement CSV.
6. Conflit de groupe.
7. Capacité exacte.
8. Capacité insuffisante.
9. Salle sans postes pour un TP.
10. Conversion de 08:30.
11. Format d'heure invalide.
12. Conversion de 00:00.
13. Conversion de 23:59.

## 6. Limites connues
Le projecteur est enregistré mais n'intervient pas dans les validations.
Le chargement CSV simple ne vérifie pas les salles et groupes.
Le constructeur de Creneau ne vérifie pas encore seul
que l'heure de début précède l'heure de fin.
