/*
 * cli.c - Boucle interactive du CLI a-Redis
 *
 * Chaque commande parsée est dispatchée vers la table de hachage :
 *   SET  → th_set()    GET   → th_get()    DEL   → th_del()
 *   LPUSH→ th_lpush()  RPUSH → th_rpush()
 *   LPOP → th_lpop()   RPOP  → th_rpop()
 */

#include <stdio.h>
#include <string.h>
#include "cli.h"

/* =========================================================================
 * Vérification du nombre d'arguments avec message d'erreur
 * ========================================================================= */

static int verifier_args(const Commande *cmd, int attendu, const char *usage)
{
    if (cmd->nb_args != attendu) {
        printf("  (erreur) Usage : %s\n", usage);
        return 0;
    }
    return 1;
}

/* =========================================================================
 * cli_demarrer — Boucle principale branchée sur le moteur
 * ========================================================================= */

void cli_demarrer(TableHachage *table)
{
    char ligne[CLI_MAX_LIGNE];
    Commande cmd;

    printf("a-Redis v%s — moteur pret\n", AR_VERSION);
    printf("Commandes : SET GET DEL LPUSH RPUSH LPOP RPOP EXIT\n");
    printf("----------------------------------------------------\n");

    while (1) {
        printf("%s", CLI_PROMPT);
        fflush(stdout);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
            printf("\n(au revoir)\n");
            break;
        }

        /* Supprimer le '\n' final */
        size_t len = strlen(ligne);
        if (len > 0 && ligne[len - 1] == '\n')
            ligne[len - 1] = '\0';

        if (parser_analyser(ligne, &cmd) != AR_OK) {
            printf("  (erreur) Parsing impossible.\n");
            continue;
        }

        switch (cmd.type) {

            case CMD_VIDE:
                break;

            case CMD_EXIT:
                printf("  Au revoir !\n");
                parser_liberer(&cmd);
                return;

            case CMD_UNKNOWN:
                printf("  (erreur) Commande inconnue : \"%s\"\n",
                       cmd.nb_args > 0 ? cmd.args[0] : "");
                break;

            /* -------------------------------------------------------
             * SET <cle> <valeur>
             * ----------------------------------------------------- */
            case CMD_SET:
                if (!verifier_args(&cmd, 3, "SET <cle> <valeur>")) break;
                if (th_set(table, cmd.args[1], cmd.args[2]) == AR_OK)
                    printf("  OK\n");
                else
                    printf("  (erreur) SET a echoue.\n");
                break;

            /* -------------------------------------------------------
             * GET <cle>
             * ----------------------------------------------------- */
            case CMD_GET: {
                if (!verifier_args(&cmd, 2, "GET <cle>")) break;
                const char *val = NULL;
                ar_status_t s = th_get(table, cmd.args[1], &val);
                if (s == AR_OK)
                    printf("  \"%s\"\n", val);
                else
                    printf("  (nil)\n");
                break;
            }

            /* -------------------------------------------------------
             * DEL <cle>
             * ----------------------------------------------------- */
            case CMD_DEL:
                if (!verifier_args(&cmd, 2, "DEL <cle>")) break;
                if (th_del(table, cmd.args[1]) == AR_OK)
                    printf("  (supprime)\n");
                else
                    printf("  (nil) — cle inexistante\n");
                break;

            /* -------------------------------------------------------
             * LPUSH <cle> <valeur>
             * ----------------------------------------------------- */
            case CMD_LPUSH:
                if (!verifier_args(&cmd, 3, "LPUSH <cle> <valeur>")) break;
                switch (th_lpush(table, cmd.args[1], cmd.args[2])) {
                    case AR_OK:     printf("  OK\n"); break;
                    case AR_EXISTS: printf("  (erreur) La cle '%s' est une chaine, pas une liste.\n", cmd.args[1]); break;
                    default:        printf("  (erreur) LPUSH a echoue.\n"); break;
                }
                break;

            /* -------------------------------------------------------
             * RPUSH <cle> <valeur>
             * ----------------------------------------------------- */
            case CMD_RPUSH:
                if (!verifier_args(&cmd, 3, "RPUSH <cle> <valeur>")) break;
                switch (th_rpush(table, cmd.args[1], cmd.args[2])) {
                    case AR_OK:     printf("  OK\n"); break;
                    case AR_EXISTS: printf("  (erreur) La cle '%s' est une chaine, pas une liste.\n", cmd.args[1]); break;
                    default:        printf("  (erreur) RPUSH a echoue.\n"); break;
                }
                break;

            /* -------------------------------------------------------
             * LPOP <cle>
             * ----------------------------------------------------- */
            case CMD_LPOP: {
                if (!verifier_args(&cmd, 2, "LPOP <cle>")) break;
                char *val = NULL;
                if (th_lpop(table, cmd.args[1], &val) == AR_OK) {
                    printf("  \"%s\"\n", val);
                    free(val);
                } else {
                    printf("  (nil)\n");
                }
                break;
            }

            /* -------------------------------------------------------
             * RPOP <cle>
             * ----------------------------------------------------- */
            case CMD_RPOP: {
                if (!verifier_args(&cmd, 2, "RPOP <cle>")) break;
                char *val = NULL;
                if (th_rpop(table, cmd.args[1], &val) == AR_OK) {
                    printf("  \"%s\"\n", val);
                    free(val);
                } else {
                    printf("  (nil)\n");
                }
                break;
            }
        }

        parser_liberer(&cmd);
    }
}
