# TP 6 : bibliothèques et modules

## Partie A

**A.1** Bibliothèque statique : ar a rangé regles.o et calculs.o dans libuincalculs.a. L'éditeur de liens copie le code dans l'exécutable, qui n'a besoin de rien d'autre pour tourner.

**A.2** Bibliothèque dynamique, compilée avec -fPIC pour que le code soit utilisable à n'importe quelle adresse. Au lancement, l'exécutable échoue : libuincalculs.so est introuvable. LD_LIBRARY_PATH lui dit où la chercher. L'exécutable dynamique est plus petit, car il ne contient pas le code de la bibliothèque.

**A.3** nm -C : T désigne un symbole défini dans le fichier (arrondir, moyenne, ecartType). U désigne un symbole non défini, résolu plus tard (pow, round, sqrt). ldd liste les bibliothèques partagées nécessaires. Le nom décoré _ZN3uin8arrondirEdi contient l'espace de noms, le nom de la fonction et les types des paramètres.

## Partie B

**B.1** Le module uin.regles s'importe avec import et affiche : Bien.

**B.2** Sans export devant le namespace, les déclarations ne sont pas visibles hors du module : main.cpp ne compile plus.

**B.3** Une déclaration non exportée reste invisible hors du module, même si elle est dans l'interface.

**B.4** Une macro définie dans le module n'est pas visible dans main.cpp : les macros ne traversent pas la frontière d'un module.

**B.5** import std; est expérimental avec CMake, il demande une configuration supplémentaire.

## Partie C

**C.1** Compilation complète (build du preset debug) : ___ secondes.

**C.2** Avec les en-têtes précompilés : ___ secondes.

**C.3** Modifier src/calculs.cpp recompile 1 fichier. Modifier include/uincampus/regles.hpp en recompile 4 : regles.cpp, calculs.cpp, saisie.cpp et main.cpp, car tous incluent cet en-tête, directement ou non.

## Mes observations (partie B)

- B.2 : GCC affiche "'uin' has not been declared" : le namespace n'est plus exporté.
- B.3 : GCC affiche "'interne' has not been declared" : la déclaration non exportée est invisible.
- B.4 : le programme affiche "SEUIL non visible".
