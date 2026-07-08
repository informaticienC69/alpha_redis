/*
 * liste_simple.c - Implémentation de la liste chaînée simple
 *
 * Usage : chaînage séparé pour la gestion des collisions dans la
 * table de hachage (Brique 3).
 */

#include <string.h>
#include "liste_simple.h"

/* =========================================================================
 * Création d'un nœud
 * ========================================================================= */

NoeudSimple *ns_creer_noeud(const char *cle, const char *valeur)
{
    NoeudSimple *n = malloc(sizeof(NoeudSimple));
    if (!n) return NULL;

    n->cle    = strdup(cle);
    n->valeur = strdup(valeur);

    if (!n->cle || !n->valeur) {
        free(n->cle);
        free(n->valeur);
        free(n);
        return NULL;
    }
    n->suivant = NULL;
    return n;
}

/* =========================================================================
 * Insertion / mise à jour
 * ========================================================================= */

NoeudSimple *ns_inserer(NoeudSimple *tete, const char *cle, const char *valeur)
{
    /* Cas 1 : la clé existe déjà → mise à jour de la valeur (pas de nouveau nœud) */
    for (NoeudSimple *c = tete; c != NULL; c = c->suivant) {
        if (strcmp(c->cle, cle) == 0) {
            char *nv = strdup(valeur);
            if (!nv) return tete; /* échec silencieux : on conserve l'ancienne valeur */
            free(c->valeur);
            c->valeur = nv;
            return tete;
        }
    }

    /* Cas 2 : nouvelle clé → insertion en tête, O(1) */
    NoeudSimple *nouveau = ns_creer_noeud(cle, valeur);
    if (!nouveau) return tete;
    nouveau->suivant = tete;
    return nouveau;
}

/* =========================================================================
 * Recherche
 * ========================================================================= */

const char *ns_rechercher(NoeudSimple *tete, const char *cle)
{
    for (NoeudSimple *c = tete; c != NULL; c = c->suivant) {
        if (strcmp(c->cle, cle) == 0)
            return c->valeur;
    }
    return NULL;
}

/* =========================================================================
 * Suppression
 * ========================================================================= */

NoeudSimple *ns_supprimer(NoeudSimple *tete, const char *cle)
{
    NoeudSimple *courant  = tete;
    NoeudSimple *precedent = NULL;

    while (courant != NULL) {
        if (strcmp(courant->cle, cle) == 0) {
            if (precedent == NULL)
                tete = courant->suivant;   /* suppression de la tête */
            else
                precedent->suivant = courant->suivant;

            free(courant->cle);
            free(courant->valeur);
            free(courant);
            return tete;
        }
        precedent = courant;
        courant   = courant->suivant;
    }
    return tete; /* clé non trouvée : liste inchangée */
}

/* =========================================================================
 * Libération
 * ========================================================================= */

void ns_liberer(NoeudSimple *tete)
{
    while (tete != NULL) {
        NoeudSimple *suivant = tete->suivant;
        free(tete->cle);
        free(tete->valeur);
        free(tete);
        tete = suivant;
    }
}

/* =========================================================================
 * Affichage (debug)
 * ========================================================================= */

void ns_afficher(const NoeudSimple *tete)
{
    printf("[");
    for (const NoeudSimple *c = tete; c != NULL; c = c->suivant) {
        printf("(%s: %s)", c->cle, c->valeur);
        if (c->suivant != NULL) printf(" -> ");
    }
    printf("]\n");
}
