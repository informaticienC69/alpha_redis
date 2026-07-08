/*
 * test_table_hachage.c - Tests de validation
 *
 * Valide :
 *   - SET / GET / DEL (insertion, mise à jour, suppression, clé absente)
 *   - LPUSH / RPUSH / LPOP / RPOP sur des clés de type Liste
 *   - Une clé stocke bien SOIT une chaîne, SOIT une liste (bascule
 *     de type et rejet d'un mauvais type)
 *   - Retrouver les clés après un grand nombre d'insertions
 *     (validation du redimensionnement / facteur de charge)
 *
 * Même mini-framework que test_hachage.c et test_listes.c.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table_hachage.h"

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
 * Test 1 : SET / GET / DEL de base
 * ========================================================================= */

static void test_set_get_del(void)
{
    printf("\n--- SET / GET / DEL ---\n");
    TableHachage *t = th_creer(0);
    TEST("th_creer retourne non-NULL", t != NULL);

    TEST("SET 'nom' = 'Seynabou'", th_set(t, "nom", "Seynabou") == AR_OK);

    const char *v = NULL;
    TEST("GET 'nom' == 'Seynabou'", th_get(t, "nom", &v) == AR_OK && strcmp(v, "Seynabou") == 0);

    /* Mise à jour */
    TEST("SET 'nom' = 'Awa' (mise a jour)", th_set(t, "nom", "Awa") == AR_OK);
    TEST("GET 'nom' == 'Awa'", th_get(t, "nom", &v) == AR_OK && strcmp(v, "Awa") == 0);

    /* Clé absente */
    TEST("GET 'inexistant' == AR_NOTFOUND", th_get(t, "inexistant", &v) == AR_NOTFOUND);
    TEST("DEL 'inexistant' == AR_NOTFOUND", th_del(t, "inexistant") == AR_NOTFOUND);

    /* Suppression réelle */
    TEST("DEL 'nom' == AR_OK", th_del(t, "nom") == AR_OK);
    TEST("GET 'nom' apres DEL == AR_NOTFOUND", th_get(t, "nom", &v) == AR_NOTFOUND);

    th_liberer(t);
}

/* =========================================================================
 * Test 2 : LPUSH / RPUSH / LPOP / RPOP
 * ========================================================================= */

static void test_listes(void)
{
    printf("\n--- LPUSH / RPUSH / LPOP / RPOP ---\n");
    TableHachage *t = th_creer(0);

    /* RPUSH b, c puis LPUSH a -> attendu : a <-> b <-> c */
    TEST("RPUSH 'ma_liste' 'b'", th_rpush(t, "ma_liste", "b") == AR_OK);
    TEST("RPUSH 'ma_liste' 'c'", th_rpush(t, "ma_liste", "c") == AR_OK);
    TEST("LPUSH 'ma_liste' 'a'", th_lpush(t, "ma_liste", "a") == AR_OK);

    char *v = NULL;
    TEST("LPOP 'ma_liste' == 'a'", th_lpop(t, "ma_liste", &v) == AR_OK && strcmp(v, "a") == 0);
    free(v);

    TEST("RPOP 'ma_liste' == 'c'", th_rpop(t, "ma_liste", &v) == AR_OK && strcmp(v, "c") == 0);
    free(v);

    /* Il reste "b" : dernier LPOP doit vider et nettoyer la clé */
    TEST("dernier LPOP 'ma_liste' == 'b'", th_lpop(t, "ma_liste", &v) == AR_OK && strcmp(v, "b") == 0);
    free(v);

    TEST("LPOP sur liste videe -> AR_NOTFOUND", th_lpop(t, "ma_liste", &v) == AR_NOTFOUND);
    TEST("RPOP sur cle disparue -> AR_NOTFOUND", th_rpop(t, "ma_liste", &v) == AR_NOTFOUND);

    th_liberer(t);
}

/* =========================================================================
 * Test 3 : une clé est SOIT une chaîne SOIT une liste
 * ========================================================================= */

static void test_exclusivite_type(void)
{
    printf("\n--- Exclusivite chaine/liste ---\n");
    TableHachage *t = th_creer(0);

    /* SET puis LPUSH sur la meme cle : LPUSH doit etre refuse */
    TEST("SET 'cle' = 'valeur'", th_set(t, "cle", "valeur") == AR_OK);
    TEST("LPUSH sur cle-chaine -> AR_EXISTS", th_lpush(t, "cle", "x") == AR_EXISTS);

    /* LPUSH puis SET sur la meme cle : SET doit remplacer la liste */
    TableHachage *t2 = th_creer(0);
    TEST("LPUSH 'cle2' 'x'", th_lpush(t2, "cle2", "x") == AR_OK);
    TEST("SET 'cle2' remplace la liste", th_set(t2, "cle2", "chaine") == AR_OK);

    const char *v = NULL;
    TEST("GET 'cle2' == 'chaine'", th_get(t2, "cle2", &v) == AR_OK && strcmp(v, "chaine") == 0);

    char *lv = NULL;
    TEST("LPOP 'cle2' -> AR_NOTFOUND (plus une liste)", th_lpop(t2, "cle2", &lv) == AR_NOTFOUND);

    th_liberer(t);
    th_liberer(t2);
}

/* =========================================================================
 * Test 4 : grand nombre d'insertions (validation du redimensionnement)
 * ========================================================================= */

static void test_grand_nombre_insertions(void)
{
    printf("\n--- Grand nombre d'insertions (facteur de charge) ---\n");
    TableHachage *t = th_creer(4); /* petite table de depart : force le resize */

    const int N = 500;
    char cle[32];
    char valeur[32];

    for (int i = 0; i < N; i++) {
        snprintf(cle, sizeof(cle), "cle_%d", i);
        snprintf(valeur, sizeof(valeur), "valeur_%d", i);
        th_set(t, cle, valeur);
    }
    TEST("nb_cles == N apres insertions", t->nb_cles == (size_t)N);
    TEST("facteur de charge maitrise (<= 0.75)",
         (double)t->nb_cles / (double)t->taille <= TH_FACTEUR_CHARGE_MAX);

    /* Toutes les cles doivent etre retrouvees */
    int toutes_trouvees = 1;
    for (int i = 0; i < N; i++) {
        snprintf(cle, sizeof(cle), "cle_%d", i);
        snprintf(valeur, sizeof(valeur), "valeur_%d", i);
        const char *v = NULL;
        if (th_get(t, cle, &v) != AR_OK || strcmp(v, valeur) != 0) {
            toutes_trouvees = 0;
            break;
        }
    }
    TEST("toutes les cles retrouvees apres redimensionnement(s)", toutes_trouvees);

    th_liberer(t);
}

/* =========================================================================
 * Point d'entrée
 * ========================================================================= */

int main(void)
{
    printf("============================================\n");
    printf("  a-Redis - Tests Brique 3 : Table de hachage\n");
    printf("============================================\n");

    test_set_get_del();
    test_listes();
    test_exclusivite_type();
    test_grand_nombre_insertions();

    printf("\n============================================\n");
    printf("  Resultats : %d/%d tests passes", tests_passed, tests_total);
    if (tests_failed > 0)
        printf(" (%d ECHECS)\n", tests_failed);
    else
        printf(" - TOUT OK\n");
    printf("============================================\n");

    return (tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
