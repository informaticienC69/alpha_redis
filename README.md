# a-Redis

**Moteur de stockage NoSQL In-Memory — Projet ASD**  
École Supérieure Polytechnique de Dakar · DIC1 · Encadrant : Ibrahima Gaye

---

## Description

a-Redis est un moteur de stockage clé-valeur in-memory implémenté en **C pur (C11)**, inspiré du logiciel Redis. Il repose sur une table de hachage construite entièrement à la main (algorithme DJB2 + chaînage séparé par listes chaînées), sans utiliser aucune collection de la bibliothèque standard.

L'architecture suit une logique **« brique par brique »** : chaque membre de l'équipe a développé une couche indépendante qui s'assemble avec les autres.

---

## Résultats des tests (vérifiés sur machine)

| Suite de tests              | Tests passés | Statut   |
|-----------------------------|:------------:|----------|
| Brique 1 — Listes (M2)      | **18 / 18**  | ✅ TOUT OK |
| Brique 2 — DJB2 (M3)        | **5 / 5**    | ✅ TOUT OK |
| Brique 3 — Table hachage (M4)| **26 / 26** | ✅ TOUT OK |
| Couche CLI — Parser (M5)    | **39 / 39**  | ✅ TOUT OK |
| Compilation globale          | 0 erreur, 0 warning | ✅ OK |

---

## Contributions par membre

### Membre 1 — Fondation, Makefile, Git, appui général

Responsable de la mise en place de l'environnement de travail commun et du soutien transversal à toute l'équipe.

| Fichier | Rôle |
|---------|------|
| `include/common.h` | Types partagés (`ar_status_t`, `AR_OK`, `AR_ERR`, `AR_NOTFOUND`, `AR_NOMEM`, `AR_EXISTS`), macros `AR_MALLOC` / `AR_FREE` / `AR_VERSION` |
| `main.c` | Point d'entrée du programme : initialise la table, lance le CLI, libère la mémoire |
| `Makefile` | Compilation de l'ensemble du projet (règles `all`, `test`, `valgrind`, `clean`) |
| `.gitignore` | Exclusion des binaires et fichiers temporaires |
| `tests/test_foundation.c` | Tests de validation de la fondation |

---

### Membre 2 — Brique 1 : Listes chaînées

Structures de données de base utilisées par toutes les autres briques.

| Fichier | Rôle |
|---------|------|
| `include/liste_simple.h` | Interface de la liste simplement chaînée (chaînage des collisions dans la table) |
| `src/core/liste_simple.c` | Implémentation : `ns_inserer`, `ns_rechercher`, `ns_supprimer`, `ns_liberer` |
| `include/liste_double.h` | Interface de la liste doublement chaînée (stockage des listes Redis : LPUSH/RPUSH…) |
| `src/core/liste_double.c` | Implémentation : `ld_creer`, `ld_push_front`, `ld_push_back`, `ld_pop_front`, `ld_pop_back`, `ld_est_vide`, `ld_liberer` |
| `tests/core/test_listes.c` | 18 tests : insertions, suppressions, cas limites (liste vide, 1 élément) |

---

### Membre 3 — Brique 2 : Algorithme de hachage DJB2

Fonction de hachage au cœur du moteur : transforme une clé texte en index numérique.

| Fichier | Rôle |
|---------|------|
| `include/hachage.h` | Déclaration de `hash_djb2` |
| `src/core/hachage.c` | Implémentation de l'algorithme DJB2 : `hash = hash * 33 + c` |
| `tests/core/test_hachage.c` | 5 tests sur 40 mots : déterminisme, 0 collision sur 780 paires, sensibilité à la casse, modulo valide |

---

### Membre 4 — Brique 3 : Table de hachage + assemblage

Cœur du moteur : assemble les Briques 1 et 2 pour implémenter toutes les opérations de stockage.

| Fichier | Rôle |
|---------|------|
| `include/table_hachage.h` | Interface complète de la table : structures `TableHachage` et `NoeudListeIndex`, déclarations de toutes les fonctions |
| `src/core/table_hachage.c` | Double tableau de chaînage (un pour les chaînes `SET`/`GET`/`DEL`, un pour les listes `LPUSH`/`RPUSH`/`LPOP`/`RPOP`), redimensionnement dynamique (facteur de charge ≤ 0.75) |
| `tests/core/test_table_hachage.c` | 26 tests : SET/GET/DEL, LPUSH/RPUSH/LPOP/RPOP, exclusivité chaîne/liste, 500 insertions avec vérification du redimensionnement |

> **Note de conception (M4)** : une clé stocke SOIT une chaîne, SOIT une liste — jamais les deux à la fois. `SET` sur une clé-liste la remplace (et libère la mémoire), et inversement.

---

### Membre 5 — Couche CLI : parser + boucle interactive

Interface utilisateur : lit les commandes tapées au clavier, les analyse et les transmet au moteur.

| Fichier | Rôle |
|---------|------|
| `include/cli.h` | Types (`CommandeType`, `Commande`), constantes (`CLI_PROMPT`, `CLI_MAX_ARGS`), interface du parser et de la boucle |
| `src/cli/parser.c` | Tokenisation par `strtok`, identification des commandes (insensible à la casse), gestion des espaces multiples et tabulations |
| `src/cli/cli.c` | Boucle infinie (`fgets` → `parser_analyser` → dispatch vers le moteur M4) avec validation des arguments et messages d'erreur clairs |
| `tests/cli/test_parser.c` | 39 tests : toutes les commandes reconnues, alias `QUIT`=`EXIT`, insensibilité à la casse (`sEt`, `SET`, `set`), ligne vide, commande inconnue, séparateurs multiples |

---

## Structure du projet

```
alpha-redis/
├── include/
│   ├── common.h              ← M1 : types, macros, constantes partagées
│   ├── liste_simple.h        ← M2 : liste chaînée simple (collisions)
│   ├── liste_double.h        ← M2 : liste doublement chaînée (LPUSH/RPUSH)
│   ├── hachage.h             ← M3 : algorithme DJB2
│   ├── table_hachage.h       ← M4 : table de hachage (cœur du moteur)
│   └── cli.h                 ← M5 : parser + boucle CLI
├── src/
│   ├── core/
│   │   ├── liste_simple.c    ← M2
│   │   ├── liste_double.c    ← M2
│   │   ├── hachage.c         ← M3
│   │   └── table_hachage.c   ← M4
│   └── cli/
│       ├── parser.c          ← M5 : tokenisation + identification des commandes
│       └── cli.c             ← M5 : boucle interactive + dispatch vers moteur
├── tests/
│   ├── test_foundation.c     ← M1 : tests de la fondation
│   ├── core/
│   │   ├── test_listes.c     ← M2 : 18 tests (liste simple + double)
│   │   ├── test_hachage.c    ← M3 : 5 tests DJB2 (40 mots)
│   │   └── test_table_hachage.c ← M4 : 26 tests SET/GET/DEL/LPUSH...
│   └── cli/
│       └── test_parser.c     ← M5 : 39 tests du parser
├── build/                    # Binaires compilés (ignoré par Git)
├── main.c                    ← M1 : point d'entrée
├── build.bat                 # Script de compilation Windows (MinGW)
└── Makefile                  ← M1 : système de build Linux/WSL
```

---

## Commandes supportées

| Commande                  | Description                              |
|---------------------------|------------------------------------------|
| `SET <clé> <valeur>`      | Stocker une valeur chaîne                |
| `GET <clé>`               | Récupérer une valeur (affiche `(nil)` si absente) |
| `DEL <clé>`               | Supprimer une clé (chaîne ou liste)      |
| `LPUSH <clé> <val>`       | Insérer en tête de liste                 |
| `RPUSH <clé> <val>`       | Insérer en queue de liste                |
| `LPOP <clé>`              | Retirer et retourner la tête de liste    |
| `RPOP <clé>`              | Retirer et retourner la queue de liste   |
| `EXIT` / `QUIT`           | Quitter le CLI                           |

> Les commandes sont insensibles à la casse : `SET`, `set`, `Set` sont tous acceptés.

---

## Compilation et exécution

### Sous Linux / WSL
```bash
make          # Compiler le projet
make test     # Lancer les tests unitaires
make valgrind # Vérifier les fuites mémoire
make clean    # Nettoyer les binaires
```

### Sous Windows (MinGW / gcc)
```bat
.\build.bat              # Compiler + lancer tous les tests
.\build\alpha-redis.exe  # Lancer le CLI interactif
```

---

## Équipe

| Membre   | Rôle principal                                                       |
|----------|----------------------------------------------------------------------|
| Membre 1 | Fondation : `common.h`, `main.c`, `Makefile`, Git, appui général    |
| Membre 2 | Brique 1 : Listes chaînées simples et doublement chaînées            |
| Membre 3 | Brique 2 : Algorithme de hachage DJB2                                |
| Membre 4 | Brique 3 : Table de hachage dynamique + assemblage SET/GET/DEL/LPUSH |
| Membre 5 | Couche CLI : parser de commandes + boucle interactive                |

---

## Prérequis

- `gcc` ≥ 11 avec support C11
- `make` (Linux/WSL) ou `gcc` MinGW (Windows)
- `valgrind` (optionnel — Linux uniquement)

---

## Version

`0.2.0` — Projet complet : 4 briques intégrées, 88 tests passés, CLI fonctionnel
