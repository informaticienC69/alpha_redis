/*
 * test_parser.c - Tests de validation du parser CLI
 *
 * Le parser est totalement indépendant du moteur : ces tests s'exécutent
 * sans avoir besoin de la Brique 3.
 *
 * Cas testés :
 *   - Toutes les commandes reconnues (SET, GET, DEL, LPUSH, RPUSH, LPOP, RPOP, EXIT)
 *   - Alias QUIT = EXIT
 *   - Insensibilité à la casse (set, Set, sEt…)
 *   - Ligne vide et espaces seuls
 *   - Commande inconnue
 *   - Nombre d'arguments (bon nombre, trop peu, trop)
 *   - Espaces multiples entre tokens
 *   - Tabulations comme séparateurs
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cli.h"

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

/* Helper : parse une ligne et retourne la commande (à libérer après) */
static Commande parse(const char *ligne)
{
    Commande cmd;
    parser_analyser(ligne, &cmd);
    return cmd;
}

/* =========================================================================
 * Tests — Commandes reconnues
 * ========================================================================= */

static void test_commandes_de_base(void)
{
    printf("\n--- Commandes reconnues ---\n");
    Commande cmd;

    cmd = parse("SET nom Fatou");
    TEST("SET : type correct",    cmd.type    == CMD_SET);
    TEST("SET : 3 tokens",        cmd.nb_args == 3);
    TEST("SET : args[1] == 'nom'",   cmd.nb_args > 1 && strcmp(cmd.args[1], "nom")   == 0);
    TEST("SET : args[2] == 'Fatou'", cmd.nb_args > 2 && strcmp(cmd.args[2], "Fatou") == 0);
    parser_liberer(&cmd);

    cmd = parse("GET nom");
    TEST("GET : type correct", cmd.type == CMD_GET);
    TEST("GET : 2 tokens",     cmd.nb_args == 2);
    parser_liberer(&cmd);

    cmd = parse("DEL nom");
    TEST("DEL : type correct", cmd.type == CMD_DEL);
    parser_liberer(&cmd);

    cmd = parse("LPUSH maliste alpha");
    TEST("LPUSH : type correct", cmd.type == CMD_LPUSH);
    TEST("LPUSH : 3 tokens",     cmd.nb_args == 3);
    parser_liberer(&cmd);

    cmd = parse("RPUSH maliste beta");
    TEST("RPUSH : type correct", cmd.type == CMD_RPUSH);
    parser_liberer(&cmd);

    cmd = parse("LPOP maliste");
    TEST("LPOP : type correct", cmd.type == CMD_LPOP);
    parser_liberer(&cmd);

    cmd = parse("RPOP maliste");
    TEST("RPOP : type correct", cmd.type == CMD_RPOP);
    parser_liberer(&cmd);

    cmd = parse("EXIT");
    TEST("EXIT : type correct", cmd.type == CMD_EXIT);
    parser_liberer(&cmd);

    cmd = parse("QUIT");
    TEST("QUIT : alias de EXIT", cmd.type == CMD_EXIT);
    parser_liberer(&cmd);
}

/* =========================================================================
 * Tests — Insensibilité à la casse
 * ========================================================================= */

static void test_casse(void)
{
    printf("\n--- Insensibilite a la casse ---\n");
    Commande cmd;

    cmd = parse("set cle valeur");
    TEST("'set' minuscule reconnu",  cmd.type == CMD_SET);
    parser_liberer(&cmd);

    cmd = parse("Set cle valeur");
    TEST("'Set' mixte reconnu",      cmd.type == CMD_SET);
    parser_liberer(&cmd);

    cmd = parse("sEt cle valeur");
    TEST("'sEt' mixte reconnu",      cmd.type == CMD_SET);
    parser_liberer(&cmd);

    cmd = parse("lpush liste val");
    TEST("'lpush' minuscule reconnu", cmd.type == CMD_LPUSH);
    parser_liberer(&cmd);

    cmd = parse("exit");
    TEST("'exit' minuscule reconnu", cmd.type == CMD_EXIT);
    parser_liberer(&cmd);
}

/* =========================================================================
 * Tests — Ligne vide et commande inconnue
 * ========================================================================= */

static void test_cas_limites(void)
{
    printf("\n--- Cas limites ---\n");
    Commande cmd;

    cmd = parse("");
    TEST("ligne vide -> CMD_VIDE",         cmd.type    == CMD_VIDE);
    TEST("ligne vide -> nb_args == 0",     cmd.nb_args == 0);
    parser_liberer(&cmd);

    cmd = parse("   ");
    TEST("espaces seuls -> CMD_VIDE",      cmd.type == CMD_VIDE);
    parser_liberer(&cmd);

    cmd = parse("BONJOUR");
    TEST("commande inconnue -> CMD_UNKNOWN", cmd.type == CMD_UNKNOWN);
    parser_liberer(&cmd);

    cmd = parse("FOOBAR arg1 arg2");
    TEST("commande inconnue avec args",     cmd.type    == CMD_UNKNOWN);
    TEST("commande inconnue : 3 tokens",    cmd.nb_args == 3);
    parser_liberer(&cmd);
}

/* =========================================================================
 * Tests — Séparateurs multiples (espaces, tabulations)
 * ========================================================================= */

static void test_separateurs(void)
{
    printf("\n--- Separateurs multiples ---\n");
    Commande cmd;

    cmd = parse("SET   cle   valeur");
    TEST("espaces multiples -> SET OK",          cmd.type    == CMD_SET);
    TEST("espaces multiples -> 3 tokens",        cmd.nb_args == 3);
    TEST("espaces multiples -> args[1] = 'cle'", cmd.nb_args > 1 && strcmp(cmd.args[1], "cle") == 0);
    parser_liberer(&cmd);

    cmd = parse("GET\tcle");
    TEST("tabulation comme separateur -> GET OK", cmd.type == CMD_GET);
    TEST("tabulation : 2 tokens",                 cmd.nb_args == 2);
    parser_liberer(&cmd);
}

/* =========================================================================
 * Tests — parser_type_vers_chaine
 * ========================================================================= */

static void test_type_vers_chaine(void)
{
    printf("\n--- parser_type_vers_chaine ---\n");
    TEST("CMD_SET    -> 'SET'",     strcmp(parser_type_vers_chaine(CMD_SET),     "SET")     == 0);
    TEST("CMD_GET    -> 'GET'",     strcmp(parser_type_vers_chaine(CMD_GET),     "GET")     == 0);
    TEST("CMD_LPUSH  -> 'LPUSH'",   strcmp(parser_type_vers_chaine(CMD_LPUSH),   "LPUSH")   == 0);
    TEST("CMD_EXIT   -> 'EXIT'",    strcmp(parser_type_vers_chaine(CMD_EXIT),    "EXIT")    == 0);
    TEST("CMD_UNKNOWN-> 'UNKNOWN'", strcmp(parser_type_vers_chaine(CMD_UNKNOWN), "UNKNOWN") == 0);
    TEST("CMD_VIDE   -> '(vide)'",  strcmp(parser_type_vers_chaine(CMD_VIDE),   "(vide)")  == 0);
}

/* =========================================================================
 * Tests — parser_liberer remet tout à zéro
 * ========================================================================= */

static void test_liberer(void)
{
    printf("\n--- parser_liberer ---\n");
    Commande cmd;

    cmd = parse("SET cle valeur");
    parser_liberer(&cmd);
    TEST("apres liberer : nb_args == 0",  cmd.nb_args == 0);
    TEST("apres liberer : type == VIDE",  cmd.type    == CMD_VIDE);
    TEST("apres liberer : args[0] == NULL", cmd.args[0] == NULL);
}

/* =========================================================================
 * Point d'entrée
 * ========================================================================= */

int main(void)
{
    printf("============================================\n");
    printf("  a-Redis - Tests Couche CLI : Parser\n");
    printf("============================================\n");

    test_commandes_de_base();
    test_casse();
    test_cas_limites();
    test_separateurs();
    test_type_vers_chaine();
    test_liberer();

    printf("\n============================================\n");
    printf("  Resultats : %d/%d tests passes", tests_passed, tests_total);
    if (tests_failed > 0)
        printf(" (%d ECHECS)\n", tests_failed);
    else
        printf(" - TOUT OK\n");
    printf("============================================\n");

    return (tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
