/*
 * table_hachage.h - Tableau dynamique + assemblage (Brique 3)
 *
 * École Supérieure Polytechnique de Dakar - DIC1 - Module ASD
 * Projet : a-Redis
 *
 * Rôle : c'est le cœur du moteur. On assemble ici :
 *   - le tableau dynamique (l'ossature),
 *   - hash_djb2 (Brique 2) pour calculer l'index d'une clé,
 *   - NoeudSimple / liste_simple.h (Brique 1) pour le chaînage séparé
 *     des clés de type "chaîne",
 *   - ListeDouble / liste_double.h (Brique 1) pour les clés de type
 *     "liste" (LPUSH/RPUSH/LPOP/RPOP).
 *
 * Point de conception important :
 * -------------------------------
 * Le sujet impose qu'une clé puisse stocker SOIT une chaîne, SOIT une
 * liste doublement chainée. Mais NoeudSimple (liste_simple.h) ne
 * porte qu'un champ `valeur` de type `char *` : il n'y a pas de place
 * pour y ranger un pointeur ListeDouble* sans dénaturer son type.
 *
 * Plutôt que de modifier le code existant, la Brique 3 maintient
 * DEUX tableaux de chaînage séparés de même taille et utilisant le
 * même hash_djb2 :
 *   - `buckets_chaines` : des listes NoeudSimple (Brique 1), pour
 *     SET/GET/DEL,
 *   - `buckets_listes`  : des listes NoeudListeIndex (propres à la
 *     Brique 3), qui associent une clé à une ListeDouble (Brique 1),
 *     pour LPUSH/RPUSH/LPOP/RPOP.
 *
 * Une même clé ne peut exister que dans UNE seule des deux tables à
 * la fois (cohérent avec "chaîne OU liste"). SET sur une clé qui
 * était une Liste la remplace (et libère l'ancienne liste), et
 * inversement pour LPUSH/RPUSH sur une clé qui était une chaîne.
 */

#ifndef TABLE_HACHAGE_H
#define TABLE_HACHAGE_H

#include <stddef.h>
#include "common.h"
#include "liste_simple.h"
#include "liste_double.h"

/* Taille de départ du tableau si aucune n'est précisée */
#define TH_TAILLE_INITIALE   16

/* Au-delà de ce facteur de charge (nb_cles / taille), on double le
 * tableau et on rehache tout le monde. */
#define TH_FACTEUR_CHARGE_MAX 0.75

/* Maillon de chaînage pour les clés de type "Liste".
 * Voir la note de conception ci-dessus : NoeudSimple ne peut pas
 * porter une ListeDouble*, donc ce petit maillon dédié le fait. */
typedef struct NoeudListeIndex {
    char *cle;
    ListeDouble *liste;
    struct NoeudListeIndex *suivant;
} NoeudListeIndex;

typedef struct {
    NoeudSimple      **buckets_chaines; /* tableau pour SET/GET/DEL     */
    NoeudListeIndex  **buckets_listes;  /* tableau pour LPUSH/RPUSH/... */
    size_t taille;    /* nombre de cases (identique dans les 2 tableaux) */
    size_t nb_cles;   /* nombre total de clés stockées (chaînes + listes) */
} TableHachage;

/* --- Cycle de vie --- */

/* Crée une table de hachage vide. Si taille_initiale == 0, utilise
 * TH_TAILLE_INITIALE. Retourne NULL si l'allocation échoue. */
TableHachage *th_creer(size_t taille_initiale);

/* Libère la table, toutes ses listes de collision, chaînes et listes. */
void th_liberer(TableHachage *table);

/* --- Opérations sur les chaînes (O(1) amorti) --- */

/* SET : ajoute ou met à jour une clé de type chaîne.
 * Si la clé existait comme Liste, l'ancienne liste est libérée. */
ar_status_t th_set(TableHachage *table, const char *cle, const char *valeur);

/* GET : *valeur_out pointe vers la valeur interne (ne pas free()).
 * Retourne AR_NOTFOUND si la clé n'existe pas ou n'est pas une chaîne. */
ar_status_t th_get(TableHachage *table, const char *cle, const char **valeur_out);

/* DEL : supprime la clé, qu'elle soit une chaîne ou une liste.
 * Retourne AR_NOTFOUND si la clé n'existe pas. */
ar_status_t th_del(TableHachage *table, const char *cle);

/* --- Opérations sur les listes (O(1) aux extrémités) --- */

/* LPUSH : crée la liste si besoin, insère en tête.
 * Retourne AR_EXISTS si la clé existe déjà comme chaîne. */
ar_status_t th_lpush(TableHachage *table, const char *cle, const char *valeur);

/* RPUSH : crée la liste si besoin, insère en queue.
 * Retourne AR_EXISTS si la clé existe déjà comme chaîne. */
ar_status_t th_rpush(TableHachage *table, const char *cle, const char *valeur);

/* LPOP : *valeur_out reçoit une chaîne allouée (à free() par l'appelant).
 * Retourne AR_NOTFOUND si la clé n'existe pas ou si la liste est vide. */
ar_status_t th_lpop(TableHachage *table, const char *cle, char **valeur_out);

/* RPOP : *valeur_out reçoit une chaîne allouée (à free() par l'appelant).
 * Retourne AR_NOTFOUND si la clé n'existe pas ou si la liste est vide. */
ar_status_t th_rpop(TableHachage *table, const char *cle, char **valeur_out);

#endif /* TABLE_HACHAGE_H */
