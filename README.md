# a-Redis

**Moteur de stockage NoSQL In-Memory — Projet ASD**
École Supérieure Polytechnique de Dakar · DIC1 · Encadrant : Ibrahima Gaye

---

## Description

a-Redis est un moteur de stockage clé-valeur in-memory, implémenté en **C pur**, inspiré de Redis. Il repose sur une table de hachage construite entièrement à la main (algorithme DJB2 + chaînage séparé par listes chaînées), sans utiliser aucune collection de la bibliothèque standard.

---

## Structure du projet

```
alpha-redis/
├── include/
│   └── common.h          # Types, macros et constantes communs
├── src/
│   ├── core/             # Briques 1, 2, 3 (listes, hachage, table)
│   └── cli/              # Interpréteur de commandes
├── tests/
│   ├── test_foundation.c # Tests de la fondation (Jour 1)
│   ├── core/             # Tests unitaires des briques
│   └── cli/              # Tests du parser CLI
├── build/                # Binaires compilés (ignoré par Git)
├── docs/                 # Documentation
├── main.c                # Point d'entrée
└── Makefile              # Compilation automatisée
```

---

## Compilation

```bash
# Compiler le projet
make

# Lancer les tests
make test

# Vérifier les fuites mémoire (nécessite Valgrind)
make valgrind

# Afficher l'aide
make help

# Nettoyer
make clean
```

---

## Commandes supportées (cible Jour 2)

| Commande                  | Description                        |
|---------------------------|------------------------------------|
| `SET <clé> <valeur>`      | Stocker une valeur                 |
| `GET <clé>`               | Récupérer une valeur               |
| `DEL <clé>`               | Supprimer une clé                  |
| `LPUSH <clé> <val>`       | Insérer en tête de liste           |
| `RPUSH <clé> <val>`       | Insérer en queue de liste          |
| `LPOP <clé>`              | Retirer et retourner la tête       |
| `RPOP <clé>`              | Retirer et retourner la queue      |
| `EXIT` / `QUIT`           | Quitter le CLI                     |

---

## Équipe

| Membre   | Rôle                                              |
|----------|---------------------------------------------------|
| Membre 1 | Fondation, Makefile, Git, Valgrind, appui général |
| Membre 2 | Brique 1 : Listes chaînées (simple + double)      |
| Membre 3 | Brique 2 : Algorithme de hachage DJB2             |
| Membre 4 | Brique 3 : Table de hachage + assemblage          |
| Membre 5 | Couche CLI : parser + boucle de commandes         |

---

## Prérequis

- `gcc` ≥ 11 avec support C11
- `make`
- `valgrind` (optionnel, pour l'analyse mémoire)

---

## Version

`0.1.0` — Fondation posée (Jour 1)
