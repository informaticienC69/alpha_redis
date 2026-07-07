/*
 * test_foundation.c - Tests de validation de la fondation (Jour 1)
 *
 * Ce programme vérifie que :
 *   1. Les headers incluent correctement
 *   2. Les macros utilitaires fonctionnent (AR_MALLOC, AR_FREE, AR_STRDUP)
 *   3. Les codes de retour sont bien définis
 *   4. Les constantes globales sont accessibles
 *
 * Chaque test affiche PASS ou FAIL. Le programme retourne 0 si tous
 * les tests passent, 1 sinon (pour l'intégration CI/Makefile).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

/* =========================================================================
 * Mini framework de test maison (aucune dépendance externe)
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
 * Tests
 * ========================================================================= */

static void test_status_codes(void)
{
    printf("\n--- Codes de retour ---\n");
    TEST("AR_OK      == 0",  AR_OK      == 0);
    TEST("AR_ERR     == -1", AR_ERR     == -1);
    TEST("AR_NOMEM   == -2", AR_NOMEM   == -2);
    TEST("AR_NOTFOUND== -3", AR_NOTFOUND== -3);
    TEST("AR_EXISTS  == -4", AR_EXISTS  == -4);
}

static void test_constants(void)
{
    printf("\n--- Constantes ---\n");
    TEST("AR_MAX_KEY_LEN == 256",  AR_MAX_KEY_LEN  == 256);
    TEST("AR_MAX_VAL_LEN == 1024", AR_MAX_VAL_LEN  == 1024);
    TEST("AR_VERSION non-null",    AR_VERSION      != NULL);
    TEST("AR_VERSION commence par '0'", AR_VERSION[0] == '0');
}

static void test_ar_malloc(void)
{
    printf("\n--- AR_MALLOC ---\n");
    char *buf = NULL;
    AR_MALLOC(buf, 64);
    TEST("AR_MALLOC retourne non-NULL", buf != NULL);
    memset(buf, 0, 64);
    buf[0] = 'A';
    buf[63] = 'Z';
    TEST("Écriture dans le buffer OK", buf[0] == 'A' && buf[63] == 'Z');
    AR_FREE(buf);
    TEST("AR_FREE met le pointeur à NULL", buf == NULL);
}

static void test_ar_strdup(void)
{
    printf("\n--- AR_STRDUP ---\n");
    const char *original = "hello-alpha-redis";
    char *copy = NULL;
    AR_STRDUP(copy, original);
    TEST("AR_STRDUP retourne non-NULL", copy != NULL);
    TEST("AR_STRDUP contenu identique", strcmp(copy, original) == 0);
    TEST("AR_STRDUP pointeur différent", copy != original);
    AR_FREE(copy);
    TEST("AR_FREE après STRDUP OK", copy == NULL);
}

static void test_ar_assert(void)
{
    printf("\n--- AR_ASSERT (test d'une condition vraie) ---\n");
    /* On ne teste que le cas positif - le cas négatif appelle abort() */
    AR_ASSERT(1 == 1, "1 == 1 doit toujours être vrai");
    TEST("AR_ASSERT condition vraie ne crashe pas", 1);
}

/* =========================================================================
 * Point d'entrée
 * ========================================================================= */

int main(void)
{
    printf("============================================\n");
    printf("  a-Redis - Tests de fondation (Jour 1)\n");
    printf("============================================\n");

    test_status_codes();
    test_constants();
    test_ar_malloc();
    test_ar_strdup();
    test_ar_assert();

    printf("\n============================================\n");
    printf("  Résultats : %d/%d tests passés", tests_passed, tests_total);
    if (tests_failed > 0) {
        printf(" (%d ÉCHECS)\n", tests_failed);
    } else {
        printf(" - TOUT OK ✓\n");
    }
    printf("============================================\n");

    return (tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
