# Interpréteur Lisp en C

Interpréteur interactif (REPL) d'un petit langage de type Lisp, écrit en C.

## État actuel (v0.1)
- Grammaire définie avec la bibliothèque de combinateurs d'analyse [mpc](https://github.com/orangeduck/mpc)
- Expressions arithmétiques en **notation polonaise** (préfixe), imbriquées : `+ 1 (* 2 3)`
- Opérateurs `+ - * /` sur des entiers, avec un nombre quelconque d'opérandes
- Évaluation récursive de l'arbre syntaxique (AST)
- Gestion des erreurs, propagées depuis les sous-expressions : division par zéro, nombre invalide (dépassement), opérateur inconnu
- Historique des commandes (editline)

```
program> + 1 2
3
program> * 2 (+ 3 4)
14
program> + 1 (/ 10 0)
Error: Zero division error.
```

## Compilation
Linux / macOS (nécessite `libedit`) :
```sh
gcc -std=c99 -Wall hello_world.c mpc.c ErrorHandler.c -ledit -lm -o lisp
./lisp
```

## Structure
| Fichier | Rôle |
|---|---|
| `hello_world.c` | Grammaire, évaluation et boucle REPL |
| `ErrorHandler.c/.h` | Type de valeur `pval` (nombre ou erreur) et affichage |
| `mpc.c/.h` | Bibliothèque mpc (Daniel Holden, licence BSD), incluse telle quelle |

## Pistes
- Variables, fonctions, listes (S-expressions et Q-expressions)
