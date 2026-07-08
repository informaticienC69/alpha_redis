/*
 * liste_double.h - Liste doublement chaînée (usage métier)
 *
 * Rôle : porter le type de données "Liste" du moteur a-Redis.
 * Supporte LPUSH / RPUSH / LPOP / RPOP avec des insertions et
 * extractions en O(1) aux deux extrémités grâce aux pointeurs
 * tete ET queue conservés dans la structure ListeDouble.
 */

#ifndef LISTE_DOUBLE_H
#define LISTE_DOUBLE_H

#include <stddef.h>   /* size_t */
#include "common.h"

/* =========================================================================
 * Structures
 * ========================================================================= */

typedef struct NoeudDouble {
    char               *valeur;
    struct NoeudDouble *precedent;
    struct NoeudDouble *suivant;
} NoeudDouble;

typedef struct {
    NoeudDouble *tete;
    NoeudDouble *queue;
    size_t       taille;
} ListeDouble;

/* =========================================================================
 * Interface publique
 * ========================================================================= */

/* Crée une liste doublement chaînée vide. Retourne NULL si malloc échoue. */
ListeDouble *ld_creer(void);

/* LPUSH : insère en tête, O(1). */
void ld_push_front(ListeDouble *liste, const char *valeur);

/* RPUSH : insère en queue, O(1). */
void ld_push_back(ListeDouble *liste, const char *valeur);

/*
 * LPOP : extrait et supprime l'élément de tête.
 * Retourne la valeur (chaîne allouée — à free() par l'appelant),
 * ou NULL si la liste est vide.
 */
char *ld_pop_front(ListeDouble *liste);

/*
 * RPOP : extrait et supprime l'élément de queue.
 * Retourne la valeur (chaîne allouée — à free() par l'appelant),
 * ou NULL si la liste est vide.
 */
char *ld_pop_back(ListeDouble *liste);

/* Retourne 1 si la liste est vide, 0 sinon. */
int ld_est_vide(const ListeDouble *liste);

/* Libère toute la liste (nœuds + valeurs + structure). */
void ld_liberer(ListeDouble *liste);

/* Affiche la liste de tête vers queue — usage debug/tests uniquement. */
void ld_afficher(const ListeDouble *liste);

#endif /* LISTE_DOUBLE_H */
