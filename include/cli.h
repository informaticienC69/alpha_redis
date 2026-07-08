/*
 * cli.h - Interface du parser et de la boucle CLI
 *
 * Rôle : lire une ligne, la découper, identifier la commande et ses arguments,
 *         puis dispatcher vers les fonctions du moteur.
 */

#ifndef CLI_H
#define CLI_H

#include "common.h"
#include "table_hachage.h"

/* =========================================================================
 * Constantes
 * ========================================================================= */

#define CLI_MAX_LIGNE  1024   /* Longueur max d'une ligne saisie     */
#define CLI_MAX_ARGS   8      /* Nombre max d'arguments par commande  */
#define CLI_PROMPT     "alpha-redis> "

/* =========================================================================
 * Types de commandes reconnues
 * ========================================================================= */

typedef enum {
    CMD_SET     = 0,  /* SET <cle> <valeur>  */
    CMD_GET,          /* GET <cle>            */
    CMD_DEL,          /* DEL <cle>            */
    CMD_LPUSH,        /* LPUSH <cle> <valeur> */
    CMD_RPUSH,        /* RPUSH <cle> <valeur> */
    CMD_LPOP,         /* LPOP <cle>           */
    CMD_RPOP,         /* RPOP <cle>           */
    CMD_EXIT,         /* EXIT | QUIT          */
    CMD_UNKNOWN,      /* Commande non reconnue */
    CMD_VIDE          /* Ligne vide / espaces  */
} CommandeType;

/* =========================================================================
 * Structure d'une commande parsée
 * ========================================================================= */

typedef struct {
    CommandeType  type;
    char         *args[CLI_MAX_ARGS]; /* args[0] = nom de la commande, args[1..n] = arguments */
    int           nb_args;            /* nombre total de tokens (commande + arguments)          */
} Commande;

/* =========================================================================
 * Interface du parser
 * ========================================================================= */

/*
 * parser_analyser — Analyse une ligne brute et remplit la structure Commande.
 *
 * La ligne est tokenisée (découpage par espaces), le premier token identifie
 * la commande (insensible à la casse), les suivants sont les arguments.
 * Les chaînes dans cmd->args[] sont allouées dynamiquement : appeler
 * parser_liberer() quand la commande n'est plus utilisée.
 *
 * Retourne AR_OK ou AR_ERR si ligne == NULL.
 */
ar_status_t parser_analyser(const char *ligne, Commande *cmd);

/*
 * parser_liberer — Libère les chaînes allouées dans une Commande.
 * Remet nb_args à 0 et type à CMD_VIDE.
 */
void parser_liberer(Commande *cmd);

/*
 * parser_type_vers_chaine — Retourne le nom lisible d'un type de commande.
 * Retourne la chaîne statique (ne pas free()).
 */
const char *parser_type_vers_chaine(CommandeType type);

/* =========================================================================
 * Interface de la boucle CLI
 * ========================================================================= */

/*
 * cli_demarrer — Lance la boucle interactive.
 *
 * Reçoit la table de hachage initialisée et dispatche chaque commande
 * parsée vers les fonctions du moteur (th_set, th_get, th_del…).
 * La boucle se termine sur CMD_EXIT ou EOF (Ctrl+D).
 */
void cli_demarrer(TableHachage *table);

#endif /* CLI_H */
