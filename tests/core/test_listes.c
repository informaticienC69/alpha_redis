/*
 * test_listes.c - Tests de validation Brique 1 : Listes chainees
 *
 * Valide :
 *   - Liste simple : insertion, mise à jour, recherche, suppression
 *     (tête, queue, dernier élément → liste vide, sur liste vide)
 *   - Liste double : LPUSH, RPUSH, LPOP, RPOP, cas limites,
 *     cohérence tete/queue après vidage et repush
 *
 * Aucune dépendance externe : mini-framework maison (cohérent avec
 * test_foundation.c). Retourne EXIT_SUCCESS si tout passe.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "liste_simple.h"
#include "liste_double.h"

/* =========================================================================
 * Mini framework maison (identique à test_foundation.c)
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
 * Tests — Liste simple
 * ========================================================================= */

static void test_liste_simple(void)
{
    printf("\n--- Liste simple (chainage separe) ---\n");
    NoeudSimple *tete = NULL;

    /* Insertions */
    tete = ns_inserer(tete, "nom",     "Seynabou");
    tete = ns_inserer(tete, "ville",   "Dakar");
    tete = ns_inserer(tete, "filiere", "SRT");

    /* Recherche */
    const char *v = ns_rechercher(tete, "ville");
    TEST("recherche 'ville' == 'Dakar'", v != NULL && strcmp(v, "Dakar") == 0);

    /* Mise à jour d'une clé existante (pas de nouveau nœud) */
    tete = ns_inserer(tete, "ville", "Thies");
    v    = ns_rechercher(tete, "ville");
    TEST("mise a jour 'ville' == 'Thies'", v != NULL && strcmp(v, "Thies") == 0);

    /* Suppression de la tête (dernier inséré = 'filiere') */
    tete = ns_supprimer(tete, "filiere");
    TEST("suppression tete : 'filiere' absent", ns_rechercher(tete, "filiere") == NULL);

    /* Suppression du dernier (le plus ancien = 'nom') */
    tete = ns_supprimer(tete, "nom");
    TEST("suppression queue : 'nom' absent", ns_rechercher(tete, "nom") == NULL);

    /* Suppression du dernier élément → liste vide */
    tete = ns_supprimer(tete, "ville");
    TEST("dernier supprime : tete == NULL", tete == NULL);

    /* Suppression sur liste vide : ne doit pas planter */
    tete = ns_supprimer(tete, "inexistant");
    TEST("suppression sur liste vide ne plante pas", tete == NULL);

    ns_liberer(tete);
}

/* =========================================================================
 * Tests — Liste double
 * ========================================================================= */

static void test_liste_double(void)
{
    printf("\n--- Liste doublement chainee (LPUSH/RPUSH/LPOP/RPOP) ---\n");
    ListeDouble *l = ld_creer();
    TEST("ld_creer retourne non-NULL", l != NULL);
    TEST("liste creee est vide",       ld_est_vide(l));

    /* RPUSH b, c puis LPUSH a → attendu : a <-> b <-> c */
    ld_push_back(l, "b");
    ld_push_back(l, "c");
    ld_push_front(l, "a");
    TEST("taille apres 3 push == 3", l->taille == 3);

    /* LPOP doit retourner "a" */
    char *v = ld_pop_front(l);
    TEST("LPOP retourne 'a'", v != NULL && strcmp(v, "a") == 0);
    free(v);

    /* RPOP doit retourner "c" */
    v = ld_pop_back(l);
    TEST("RPOP retourne 'c'", v != NULL && strcmp(v, "c") == 0);
    free(v);

    /* Il reste "b" : LPOP doit le retourner et vider la liste */
    v = ld_pop_front(l);
    TEST("dernier LPOP retourne 'b'",        v != NULL && strcmp(v, "b") == 0);
    TEST("liste vide apres derniere extract", ld_est_vide(l));
    TEST("tete et queue a NULL",              l->tete == NULL && l->queue == NULL);
    free(v);

    /* POP sur liste vide → NULL sans planter */
    TEST("LPOP sur vide retourne NULL", ld_pop_front(l) == NULL);
    TEST("RPOP sur vide retourne NULL", ld_pop_back(l)  == NULL);

    /* Repush après vidage : tete == queue pour 1 seul élément */
    ld_push_front(l, "x");
    TEST("repush : tete == queue pour 1 element", l->tete == l->queue);
    TEST("taille == 1 apres repush",              l->taille == 1);

    ld_liberer(l);
}

/* =========================================================================
 * Point d'entrée
 * ========================================================================= */

int main(void)
{
    printf("============================================\n");
    printf("  a-Redis - Tests Brique 1 : Listes\n");
    printf("============================================\n");

    test_liste_simple();
    test_liste_double();

    printf("\n============================================\n");
    printf("  Resultats : %d/%d tests passes", tests_passed, tests_total);
    if (tests_failed > 0)
        printf(" (%d ECHECS)\n", tests_failed);
    else
        printf(" - TOUT OK\n");
    printf("============================================\n");

    return (tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
