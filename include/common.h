/*
 * common.h - Types et macros communs à tout le projet a-Redis
 *
 * École Supérieure Polytechnique de Dakar - DIC1 - Module ASD
 * Projet : a-Redis - Moteur de stockage NoSQL In-Memory
 */

#ifndef ALPHA_REDIS_COMMON_H
#define ALPHA_REDIS_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Codes de retour standardisés
 * ========================================================================= */

typedef enum {
    AR_OK     =  0,   /* Succès                        */
    AR_ERR    = -1,   /* Erreur générique              */
    AR_NOMEM  = -2,   /* Allocation mémoire échouée    */
    AR_NOTFOUND = -3, /* Clé non trouvée               */
    AR_EXISTS = -4    /* Clé déjà existante            */
} ar_status_t;

/* =========================================================================
 * Macros utilitaires
 * ========================================================================= */

/* Allouer ou quitter proprement si malloc échoue */
#define AR_MALLOC(ptr, size)                                \
    do {                                                    \
        (ptr) = malloc(size);                               \
        if ((ptr) == NULL) {                                \
            fprintf(stderr, "[a-Redis] ERREUR : malloc "   \
                    "échoué (%s:%d)\n", __FILE__, __LINE__);\
            exit(EXIT_FAILURE);                             \
        }                                                   \
    } while (0)

/* Dupliquer une chaîne ou quitter */
#define AR_STRDUP(dst, src)                                 \
    do {                                                    \
        (dst) = strdup(src);                                \
        if ((dst) == NULL) {                                \
            fprintf(stderr, "[a-Redis] ERREUR : strdup "   \
                    "échoué (%s:%d)\n", __FILE__, __LINE__);\
            exit(EXIT_FAILURE);                             \
        }                                                   \
    } while (0)

/* Libérer et mettre à NULL (sécurité) */
#define AR_FREE(ptr)    \
    do {                \
        free(ptr);      \
        (ptr) = NULL;   \
    } while (0)

/* Logs de debug (activés si DEBUG est défini à la compilation) */
#ifdef DEBUG
    #define AR_LOG(fmt, ...) \
        fprintf(stderr, "[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
    #define AR_LOG(fmt, ...) ((void)0)
#endif

/* Assertion interne (toujours active) */
#define AR_ASSERT(cond, msg)                                        \
    do {                                                            \
        if (!(cond)) {                                              \
            fprintf(stderr, "[a-Redis] ASSERTION ÉCHOUÉE : %s "    \
                    "(%s:%d)\n", (msg), __FILE__, __LINE__);        \
            abort();                                                \
        }                                                           \
    } while (0)

/* =========================================================================
 * Constantes globales
 * ========================================================================= */

#define AR_VERSION      "0.1.0"
#define AR_MAX_KEY_LEN  256     /* Longueur max d'une clé   */
#define AR_MAX_VAL_LEN  1024    /* Longueur max d'une valeur */

#endif /* ALPHA_REDIS_COMMON_H */
