/*
 * liste_simple.h - Liste chaînée simple (usage interne)
 *
 * Rôle : résoudre les collisions de hachage par chaînage séparé.
 * Chaque case du tableau de hachage (Brique 3) pointera vers la
 * tête d'une de ces listes.
 *
 * Complexité :
 *   - Insertion en tête : O(1)
 *   - Recherche / suppression : O(n) dans le pire cas (liste de collision)
 */

#ifndef LISTE_SIMPLE_H
#define LISTE_SIMPLE_H

#include "common.h"

/* =========================================================================
 * Structure d'un nœud
 * ========================================================================= */

typedef struct NoeudSimple {
    char               *cle;
    char               *valeur;
    struct NoeudSimple *suivant;
} NoeudSimple;

/* =========================================================================
 * Interface publique
 * ========================================================================= */

/* Crée un nœud (clé + valeur dupliquées). Retourne NULL si malloc échoue. */
NoeudSimple *ns_creer_noeud(const char *cle, const char *valeur);

/*
 * Insère ou met à jour (cle, valeur) dans la liste.
 *   - Clé existante → met à jour la valeur, ne crée pas de nouveau nœud.
 *   - Nouvelle clé  → insertion en tête, O(1).
 * Retourne la nouvelle tête (peut être inchangée).
 */
NoeudSimple *ns_inserer(NoeudSimple *tete, const char *cle, const char *valeur);

/*
 * Recherche une clé dans la liste.
 * Retourne un pointeur vers la valeur (ne pas free()), ou NULL si absente.
 */
const char *ns_rechercher(NoeudSimple *tete, const char *cle);

/*
 * Supprime le nœud correspondant à la clé.
 * Retourne la nouvelle tête (peut changer si on supprime la tête actuelle).
 */
NoeudSimple *ns_supprimer(NoeudSimple *tete, const char *cle);

/* Libère tous les nœuds de la liste (clés, valeurs et nœuds). */
void ns_liberer(NoeudSimple *tete);

/* Affiche la liste — usage debug/tests uniquement. */
void ns_afficher(const NoeudSimple *tete);

#endif /* LISTE_SIMPLE_H */
