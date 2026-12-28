# Dossier de conception — Module « Salles et emplois du temps »

UIN-Campus, Bachelor 2, année universitaire 2026-2027 — Sujet 2
Équipe : Arzika Amoré Abdoul-Rahamane (conception), Amadou Ousseini Abdoulaye (qualité), Youssouf Akanou Ridouane (livraison)

## 1. Reformulation du sujet et périmètre

La scolarité planifie les cours de chaque semestre dans les salles et amphithéâtres du campus. Le module doit empêcher qu'une même salle, un même enseignant ou un même groupe soit occupé deux fois au même moment.

**Périmètre retenu (niveau de base)** : les cinq exigences du socle fonctionnel.

| Réf. | Fonctionnalité |
|---|---|
| EDT-01 | Gérer les salles (code, bâtiment, capacité, équipements) |
| EDT-02 | Planifier une séance (UE, enseignant, groupe, salle, jour, créneau) |
| EDT-03 | Refuser toute séance en conflit, avec un message précis |
| EDT-04 | Vérifier la capacité et les équipements requis (TP) |
| EDT-05 | Afficher l'emploi du temps d'un groupe, d'un enseignant ou d'une salle |

À cela s'ajoutent : la sauvegarde et le chargement en CSV, un menu en mode texte, un rapport d'occupation des salles et un export CSV. Les fonctionnalités avancées (recherche de salles libres, proposition automatique de créneau, export `.ics`) ne sont pas retenues.

## 2. Cas d'utilisation

**Acteur principal** : l'agent de la scolarité.

- **Planifier une séance** : l'agent saisit le type, l'UE, l'enseignant, le groupe, la salle et le créneau. Le système accepte la séance ou la refuse en indiquant la cause (salle inconnue, salle trop petite, absence de postes, conflit de salle, d'enseignant ou de groupe).
- **Consulter un emploi du temps** : l'agent donne un code (salle, enseignant ou groupe) et obtient les séances triées par jour et par heure.
- **Produire le rapport et l'export** : le système affiche les heures d'occupation de chaque salle et exporte un emploi du temps en CSV.
- **Sauvegarder** : les données sont écrites dans trois fichiers CSV et rechargées au démarrage.

## 3. Diagramme de classes
![Diagramme de classes du module salles](diagramme_classes.png)

```mermaid
classDiagram
  class Salle { -code -batiment -capacite -projecteur -postes }
  class Groupe { -code -effectif }
  class Creneau { -jour -debut -fin +chevauche(autre) bool }
  class Seance { <<abstract>> -ue -enseignant -groupe -salle +type() string +exigePostes() bool }
  class CoursMagistral
  class TD
  class TP
  class EmploiDuTemps { +ajouterSalle() +ajouterGroupe() +ajouterSeance() +planning(cle) }
  class ErreurPlanning
  Seance <|-- CoursMagistral
  Seance <|-- TD
  Seance <|-- TP
  Seance *-- Creneau
  EmploiDuTemps *-- Salle
  EmploiDuTemps *-- Groupe
  EmploiDuTemps *-- Seance
  ErreurPlanning --|> ErreurUIN
  Seance ..> UE : code d'UE
  Seance ..> Enseignant : code libre
```

`UE`, `Enseignant` et `ErreurUIN` appartiennent au socle, qui n'est pas modifié. Le module est dans l'espace de noms `uin::salles`.

## 4. Classes principales

| Classe | Responsabilité | Invariant | Type |
|---|---|---|---|
| `Salle` | Décrire une salle et ses équipements | Code et bâtiment non vides ; capacité > 0 | Entité |
| `Groupe` | Décrire un groupe d'étudiants | Code non vide ; effectif > 0 | Entité |
| `Creneau` | Représenter un horaire | 0 ≤ début < fin ≤ 24 | Objet valeur |
| `Seance` | Représenter un cours planifié | Aucun identifiant vide | Entité abstraite |
| `EmploiDuTemps` | Appliquer les règles de planification | Codes uniques ; aucune séance en conflit | Service |

Tous les invariants sont vérifiés par les constructeurs : un objet invalide ne peut pas exister. `Creneau` surcharge `==`, `<` et `<<`.

## 5. Relations et propriété

- `EmploiDuTemps` possède les salles et les groupes **par valeur** (`std::vector`) et les séances par `std::unique_ptr<Seance>`, car ces dernières sont polymorphes. Il n'y a ni `new`, ni `delete`, ni pointeur brut possédant.
- Une séance désigne sa salle, son groupe, son enseignant et son UE par **identifiant** (texte), non par pointeur. Aucune référence ne peut donc devenir pendante.
- Les codes d'UE sont vérifiés dans le semestre du socle lorsque l'option `--campus` est utilisée. Les enseignants du socle n'ont pas de matricule : ils sont désignés par un code libre.

## 6. Choix de conception

- **Hiérarchie** : `CoursMagistral`, `TD` et `TP` héritent de `Seance` (classe abstraite, destructeur virtuel). Le TP redéfinit `exigePostes()`. Ce choix permet d'ajouter un type de séance sans modifier `EmploiDuTemps`.
- **Erreurs** : `ErreurPlanning` dérive de `uin::ErreurUIN` pour les refus métier. `std::optional` signale une recherche sans résultat (`trouverSalle`). Les erreurs de fichier utilisent `uin::ErreurFichier` et `uin::FormatInvalide`.
- **Règle de conflit** : deux créneaux du même jour se chevauchent si `début(A) < fin(B)` et `début(B) < fin(A)`. Des créneaux adjacents (fin 10 h, début 10 h) ne sont pas en conflit.

## 7. Persistance

Trois fichiers CSV, séparés par des points-virgules, avec une ligne d'en-tête :

```text
salles.csv   : code;batiment;capacite;projecteur;postes      ex. A1;Bloc A;60;1;0
groupes.csv  : code;effectif                                 ex. L2-INFO;45
seances.csv  : type;ue;enseignant;groupe;salle;jour;debut;fin ex. CM;INF201;ENS01;L2-INFO;A1;1;8;10
```

Au chargement, toute donnée invalide est refusée avec le nom du fichier, le numéro de ligne et la cause.

## 8. Stratégie de test

Un programme de vérification (`verification`) exécute au moins cinq cas : capacité exactement égale acceptée, chevauchement refusé, créneaux adjacents acceptés, TP sans postes refusé et aller-retour par fichiers. Il compte deux cas d'erreur.

## 9. Planning et rôles

| Rôle | Responsabilités | Parties du code |
|---|---|---|
| Conception | Diagramme, cohérence, respect du socle | `Salle`, `Groupe`, `Creneau` |
| Qualité | Tests, avertissements, relecture | `Seance`, `EmploiDuTemps`, vérification |
| Livraison | Git, README, journal, rapport | CSV, menu, données |

Travail sur des branches courtes, fusionnées par demandes de fusion relues par un autre membre. Le journal de bord est mis à jour chaque semaine.
