# UIN-Campus - Module EDT (salles et emplois du temps)

Module C++ qui planifie des seances (CM, TD, TP) dans des salles,
et refuse les conflits de salle, d'enseignant et de groupe.

## Equipe
- Amadou Ousseini Abdoulaye (D1ll0) : seances, emploi du temps, CSV, menu, verification
- Arzika Amore Abdoulrahamane (arzikaabdoulrahamane) : classe Salle
- Youssouf Akanou Ridouane (ridouaneyoussouf9566) : documents

## Compiler et lancer
cd modules/edt
cmake -S . -B build
cmake --build build
./build/uin-edt

## Etat du projet
Fait : salles, seances, 3 conflits, capacite, CSV, affichage, menu.
Limite : pas de registre de salles.

Le socle UIN-Campus est a la racine du depot ; le module EDT est dans modules/edt.
