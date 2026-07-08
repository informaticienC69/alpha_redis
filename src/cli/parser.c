/*
 * parser.c - Analyseur syntaxique (parser) du CLI a-Redis
 *
 * Responsabilités :
 *   - Lire une ligne brute
 *   - La découper en tokens (commande + arguments)
 *   - Identifier le type de commande (insensible à la casse)
 *   - Valider le nombre d'arguments
 *
 * Totalement indépendant du moteur.
 */

#include <string.h>
#include <ctype.h>
#include "cli.h"

/* =========================================================================
 * Table de correspondance nom → type
 * ========================================================================= */

typedef struct {
    const char  *nom;
    CommandeType type;
    int          nb_args_attendus; /* nombre d'arguments APRES la commande */
} InfoCommande;

static const InfoCommande TABLE_COMMANDES[] = {
    { "SET",   CMD_SET,   2 },
    { "GET",   CMD_GET,   1 },
    { "DEL",   CMD_DEL,   1 },
    { "LPUSH", CMD_LPUSH, 2 },
    { "RPUSH", CMD_RPUSH, 2 },
    { "LPOP",  CMD_LPOP,  1 },
    { "RPOP",  CMD_RPOP,  1 },
    { "EXIT",  CMD_EXIT,  0 },
    { "QUIT",  CMD_EXIT,  0 },
};

#define NB_COMMANDES (int)(sizeof(TABLE_COMMANDES) / sizeof(TABLE_COMMANDES[0]))

/* =========================================================================
 * Utilitaires internes
 * ========================================================================= */

/* Convertit une chaîne en majuscules dans un buffer temporaire */
static void vers_majuscules(const char *src, char *dst, size_t taille)
{
    size_t i;
    for (i = 0; i < taille - 1 && src[i] != '\0'; i++)
        dst[i] = (char)toupper((unsigned char)src[i]);
    dst[i] = '\0';
}

/* =========================================================================
 * parser_analyser
 * ========================================================================= */

ar_status_t parser_analyser(const char *ligne, Commande *cmd)
{
    if (!ligne || !cmd) return AR_ERR;

    /* Initialisation */
    cmd->type    = CMD_VIDE;
    cmd->nb_args = 0;
    for (int i = 0; i < CLI_MAX_ARGS; i++)
        cmd->args[i] = NULL;

    /* Copie de travail pour strtok (ne pas modifier la chaîne originale) */
    char copie[CLI_MAX_LIGNE];
    strncpy(copie, ligne, CLI_MAX_LIGNE - 1);
    copie[CLI_MAX_LIGNE - 1] = '\0';

    /* Tokenisation par espaces / tabulations */
    char *token = strtok(copie, " \t\r\n");
    while (token != NULL && cmd->nb_args < CLI_MAX_ARGS) {
        cmd->args[cmd->nb_args] = strdup(token);
        if (!cmd->args[cmd->nb_args]) {
            /* Échec malloc : libérer ce qui a déjà été alloué */
            parser_liberer(cmd);
            return AR_NOMEM;
        }
        cmd->nb_args++;
        token = strtok(NULL, " \t\r\n");
    }

    /* Ligne vide ou uniquement des espaces */
    if (cmd->nb_args == 0) {
        cmd->type = CMD_VIDE;
        return AR_OK;
    }

    /* Identifier la commande (comparaison insensible à la casse) */
    char maj[64];
    vers_majuscules(cmd->args[0], maj, sizeof(maj));

    cmd->type = CMD_UNKNOWN;
    for (int i = 0; i < NB_COMMANDES; i++) {
        if (strcmp(maj, TABLE_COMMANDES[i].nom) == 0) {
            cmd->type = TABLE_COMMANDES[i].type;
            break;
        }
    }

    return AR_OK;
}

/* =========================================================================
 * parser_liberer
 * ========================================================================= */

void parser_liberer(Commande *cmd)
{
    if (!cmd) return;
    for (int i = 0; i < cmd->nb_args; i++) {
        free(cmd->args[i]);
        cmd->args[i] = NULL;
    }
    cmd->nb_args = 0;
    cmd->type    = CMD_VIDE;
}

/* =========================================================================
 * parser_type_vers_chaine
 * ========================================================================= */

const char *parser_type_vers_chaine(CommandeType type)
{
    switch (type) {
        case CMD_SET:     return "SET";
        case CMD_GET:     return "GET";
        case CMD_DEL:     return "DEL";
        case CMD_LPUSH:   return "LPUSH";
        case CMD_RPUSH:   return "RPUSH";
        case CMD_LPOP:    return "LPOP";
        case CMD_RPOP:    return "RPOP";
        case CMD_EXIT:    return "EXIT";
        case CMD_UNKNOWN: return "UNKNOWN";
        case CMD_VIDE:    return "(vide)";
        default:          return "?";
    }
}
