/*
 * test_hachage.c - Tests de validation Brique 2 : Algorithme DJB2
 *
 * Le plan demande explicitement :
 *   "écrire un test qui hache des dizaines de mots différents,
 *    pour vérifier qu'il génère bien des entiers distincts pour
 *    des mots différents, et surtout des entiers constants pour
 *    une même chaîne (le hachage d'un même mot doit toujours
 *    donner exactement la même valeur)."
 *
 * Ce fichier valide les deux propriétés fondamentales de DJB2.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hachage.h"

/* =========================================================================
 * Mini framework maison (cohérent avec les autres fichiers de test)
 * ========================================================================= */

static int tests_total  = 0;
static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name, cond)                                            \
    do {                                                            \
        tests_total++;                                              \
        if (cond) {                                                 \
            printf("  [PASS] %s\n", name);                         \
            tests_passed++;                                         \
        } else {                                                    \
            printf("  [FAIL] %s  (ligne %d)\n", name, __LINE__);   \
            tests_failed++;                                         \
        }                                                           \
    } while (0)

/* =========================================================================
 * Jeu de mots de test (40 mots variés)
 * ========================================================================= */

static const char *mots[] = {
    "nom", "prenom", "ville", "pays", "age",
    "couleur", "animal", "sport", "musique", "livre",
    "ecole", "classe", "module", "projet", "langage",
    "pointeur", "memoire", "tableau", "liste", "arbre",
    "hash", "index", "cle", "valeur", "collision",
    "Dakar", "Thies", "Ziguinchor", "Kaolack", "Saint-Louis",
    "alpha", "beta", "gamma", "delta", "epsilon",
    "SET", "GET", "DEL", "LPUSH", "RPUSH"
};

#define NB_MOTS (int)(sizeof(mots) / sizeof(mots[0]))

/* =========================================================================
 * Test 1 : Déterminisme — même mot → même hash à chaque appel
 * ========================================================================= */

static void test_determinisme(void)
{
    printf("\n--- Determinisme (meme mot -> meme hash) ---\n");

    int tous_ok = 1;
    for (int i = 0; i < NB_MOTS; i++) {
        unsigned long h1 = hash_djb2(mots[i]);
        unsigned long h2 = hash_djb2(mots[i]);
        unsigned long h3 = hash_djb2(mots[i]);
        if (h1 != h2 || h2 != h3) {
            printf("  [FAIL] '%s' donne des valeurs differentes !\n", mots[i]);
            tous_ok = 0;
        }
    }
    TEST("tous les mots donnent le meme hash sur 3 appels", tous_ok);
}

/* =========================================================================
 * Test 2 : Distinction — mots différents → hashs différents
 * (on vérifie les paires, on tolère au max 2 collisions sur 40 mots)
 * ========================================================================= */

static void test_distinction(void)
{
    printf("\n--- Distinction (mots differents -> hashs differents) ---\n");

    /* Calculer tous les hashs */
    unsigned long hashs[NB_MOTS];
    for (int i = 0; i < NB_MOTS; i++)
        hashs[i] = hash_djb2(mots[i]);

    /* Afficher les 5 premiers pour vérification visuelle */
    printf("  Exemples de hashs generes :\n");
    for (int i = 0; i < 5; i++)
        printf("    hash_djb2(\"%s\") = %lu\n", mots[i], hashs[i]);

    /* Compter les collisions */
    int collisions = 0;
    for (int i = 0; i < NB_MOTS; i++) {
        for (int j = i + 1; j < NB_MOTS; j++) {
            if (hashs[i] == hashs[j]) {
                printf("  [INFO] Collision : '%s' et '%s' -> %lu\n",
                       mots[i], mots[j], hashs[i]);
                collisions++;
            }
        }
    }

    printf("  Collisions detectees : %d / %d paires testees\n",
           collisions, NB_MOTS * (NB_MOTS - 1) / 2);

    /* Tolérance : max 2 collisions sur notre jeu de 40 mots */
    TEST("collisions <= 2 sur 40 mots", collisions <= 2);
}

/* =========================================================================
 * Test 3 : Sensibilité — mots similaires → hashs distincts
 * ========================================================================= */

static void test_sensibilite(void)
{
    printf("\n--- Sensibilite (mots similaires -> hashs distincts) ---\n");

    struct { const char *a; const char *b; } paires[] = {
        {"abc",  "ABC"},
        {"SET",  "set"},
        {"GET",  "get"},
        {"nom",  "Nom"},
        {"abc",  "abd"},
        {"hash", "Hash"},
    };
    int nb = (int)(sizeof(paires) / sizeof(paires[0]));

    int tous_distincts = 1;
    for (int i = 0; i < nb; i++) {
        unsigned long ha = hash_djb2(paires[i].a);
        unsigned long hb = hash_djb2(paires[i].b);
        int distincts = (ha != hb);
        printf("  hash(\"%s\")=%lu  hash(\"%s\")=%lu  -> %s\n",
               paires[i].a, ha, paires[i].b, hb,
               distincts ? "DISTINCTS" : "COLLISION");
        if (!distincts) tous_distincts = 0;
    }
    TEST("mots a casse/char different ont des hashs distincts", tous_distincts);
}

/* =========================================================================
 * Test 4 : Chaîne vide
 * ========================================================================= */

static void test_chaine_vide(void)
{
    printf("\n--- Chaine vide ---\n");
    unsigned long h = hash_djb2("");
    TEST("hash de chaine vide == 5381 (valeur initiale)", h == 5381UL);
}

/* =========================================================================
 * Test 5 : Modulo — usage réel dans la table de hachage
 * ========================================================================= */

static void test_modulo(void)
{
    printf("\n--- Modulo (usage dans la table, taille=64) ---\n");
    size_t taille = 64;
    int tous_valides = 1;
    for (int i = 0; i < NB_MOTS; i++) {
        size_t index = hash_djb2(mots[i]) % taille;
        if (index >= taille) {
            tous_valides = 0;
            break;
        }
    }
    TEST("tous les index (hash % 64) sont dans [0, 63]", tous_valides);
}

/* =========================================================================
 * Point d'entrée
 * ========================================================================= */

int main(void)
{
    printf("============================================\n");
    printf("  a-Redis - Tests Brique 2 : DJB2\n");
    printf("  %d mots testes\n", NB_MOTS);
    printf("============================================\n");

    test_determinisme();
    test_distinction();
    test_sensibilite();
    test_chaine_vide();
    test_modulo();

    printf("\n============================================\n");
    printf("  Resultats : %d/%d tests passes", tests_passed, tests_total);
    if (tests_failed > 0)
        printf(" (%d ECHECS)\n", tests_failed);
    else
        printf(" - TOUT OK\n");
    printf("============================================\n");

    return (tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
