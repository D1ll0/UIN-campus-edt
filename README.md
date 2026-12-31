# UIN-Campus — Module Emploi du temps

## Présentation
Module C++ de gestion des emplois du temps universitaires.
Il gère les séances CM, TD et TP et détecte les conflits.

## Fonctionnalités
- Gestion des séances CM, TD et TP.
- Détection des conflits de salle, enseignant et groupe.
- Vérification de la capacité des salles.
- Vérification des salles adaptées aux TP.
- Chargement des groupes et salles depuis CSV.
- Sauvegarde et chargement des séances CSV.
- Consultation par groupe, enseignant et salle.
- Menu interactif.

## Compilation

Depuis la racine du projet :

    cmake -S . -B build
    cmake --build build -j2
    ./build/modules/edt/uin-edt

## Tests
13 tests internes couvrent les conflits, les capacités,
les salles de TP, les heures et la persistance CSV.

## Limites
- Pas de gestion dynamique des salles et groupes dans le menu.
- Le projecteur est enregistré mais pas utilisé dans les validations.
- Le chargement CSV simple ne vérifie pas les salles et groupes.

## Équipe
- Amadou Ousseini Abdoulaye : séances, EDT, CSV, menu et tests.
- Arzika Amore Abdoulrahamane : classe Salle.
- Youssouf Akanou Ridouane : documentation.
