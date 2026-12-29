# TP 5 : réponses

## Partie A

**A.1** Compilé avec -fsanitize=address,undefined : aucun rapport. Capacités observées : 4, 4, 4, 4, 8, 8, 8, 8, 16, 16.

**A.2** Quand le tableau est plein (taille == capacite) :

1. On calcule la nouvelle capacité : 4 si le tableau est vide, sinon le double de l'ancienne.
2. On alloue un nouveau tableau plus grand avec new[].
3. La boucle for recopie les anciens éléments dans le nouveau tableau.
4. On libère l'ancien tableau avec delete[].
5. Le pointeur donnees pointe vers le nouveau tableau et capacite est mise à jour.

Ensuite, dans tous les cas, la valeur est écrite à l'indice taille, puis taille augmente de 1.

**A.3** Sans l'appel à liberer, LeakSanitizer signale "detected memory leaks" : Direct leak of 128 bytes, soit 16 double de 8 octets. Le tableau de capacité 16 n'a jamais été libéré.

**A.4** Avec delete au lieu de delete[], ASan signale alloc-dealloc-mismatch (operator new [] vs operator delete). Un tableau créé avec new[] doit être libéré avec delete[].

**A.5** element vérifie que i < taille avec assert. Si l'indice est trop grand, le programme s'arrête avec le message "indice hors limites". L'assert est désactivé en Release (NDEBUG).

## Partie B

**B.1** ASan signale attempting double-free, au deuxième appel de liberer.

**B.2** La ligne copie = notes copie les trois champs un par un. donnees de copie contient donc la même adresse que donnees de notes : c'est une copie superficielle. Les deux variables croient posséder le même tableau. Le premier liberer le libère, le second le libère une deuxième fois. Pour corriger, il faudrait une copie profonde : allouer un nouveau tableau et recopier les éléments (règle des 3 et des 5, chapitre 9).

## Partie C

| | À la main | std::vector |
|---|---|---|
| Lignes de code | environ 50 | environ 12 |
| Fonctions à écrire | ajouter, liberer, element | aucune |
| Libération | manuelle (liberer) | automatique |
| Erreurs possibles | fuite, double libération, new[]/delete, indice hors limites, copie superficielle | pratiquement aucune |

std::vector fait tout seul grâce au RAII : le tableau est libéré quand la variable disparaît, et la copie est une copie profonde.
