/*
 * liste_double.c - Implémentation de la liste doublement chaînée
 *
 * Usage métier : porte les commandes LPUSH / RPUSH / LPOP / RPOP
 * avec toutes les opérations aux extrémités en O(1).
 */

#include <string.h>
#include "liste_double.h"

/* =========================================================================
 * Création interne d'un nœud (statique : non visible hors de ce fichier)
 * ========================================================================= */

static NoeudDouble *creer_noeud(const char *valeur)
{
    NoeudDouble *n = malloc(sizeof(NoeudDouble));
    if (!n) return NULL;

    n->valeur = strdup(valeur);
    if (!n->valeur) {
        free(n);
        return NULL;
    }
    n->precedent = NULL;
    n->suivant   = NULL;
    return n;
}

/* =========================================================================
 * Création de la liste
 * ========================================================================= */

ListeDouble *ld_creer(void)
{
    ListeDouble *liste = malloc(sizeof(ListeDouble));
    if (!liste) return NULL;
    liste->tete   = NULL;
    liste->queue  = NULL;
    liste->taille = 0;
    return liste;
}

/* =========================================================================
 * LPUSH — insertion en tête, O(1)
 * ========================================================================= */

void ld_push_front(ListeDouble *liste, const char *valeur)
{
    if (!liste) return;
    NoeudDouble *n = creer_noeud(valeur);
    if (!n) return;

    n->suivant  = liste->tete;
    n->precedent = NULL;

    if (liste->tete != NULL)
        liste->tete->precedent = n;
    else
        liste->queue = n; /* liste était vide : n devient aussi la queue */

    liste->tete = n;
    liste->taille++;
}

/* =========================================================================
 * RPUSH — insertion en queue, O(1)
 * ========================================================================= */

void ld_push_back(ListeDouble *liste, const char *valeur)
{
    if (!liste) return;
    NoeudDouble *n = creer_noeud(valeur);
    if (!n) return;

    n->precedent = liste->queue;
    n->suivant   = NULL;

    if (liste->queue != NULL)
        liste->queue->suivant = n;
    else
        liste->tete = n; /* liste était vide : n devient aussi la tête */

    liste->queue = n;
    liste->taille++;
}

/* =========================================================================
 * LPOP — extraction de la tête, O(1)
 * ========================================================================= */

char *ld_pop_front(ListeDouble *liste)
{
    if (!liste || liste->tete == NULL) return NULL;

    NoeudDouble *ancien = liste->tete;
    char        *valeur = ancien->valeur; /* transfert de propriété à l'appelant */

    liste->tete = ancien->suivant;
    if (liste->tete != NULL)
        liste->tete->precedent = NULL;
    else
        liste->queue = NULL; /* la liste vient de se vider */

    free(ancien);
    liste->taille--;
    return valeur;
}

/* =========================================================================
 * RPOP — extraction de la queue, O(1)
 * ========================================================================= */

char *ld_pop_back(ListeDouble *liste)
{
    if (!liste || liste->queue == NULL) return NULL;

    NoeudDouble *ancien = liste->queue;
    char        *valeur = ancien->valeur;

    liste->queue = ancien->precedent;
    if (liste->queue != NULL)
        liste->queue->suivant = NULL;
    else
        liste->tete = NULL; /* la liste vient de se vider */

    free(ancien);
    liste->taille--;
    return valeur;
}

/* =========================================================================
 * Utilitaires
 * ========================================================================= */

int ld_est_vide(const ListeDouble *liste)
{
    return (liste == NULL || liste->tete == NULL);
}

void ld_liberer(ListeDouble *liste)
{
    if (!liste) return;
    NoeudDouble *courant = liste->tete;
    while (courant != NULL) {
        NoeudDouble *suivant = courant->suivant;
        free(courant->valeur);
        free(courant);
        courant = suivant;
    }
    free(liste);
}

void ld_afficher(const ListeDouble *liste)
{
    if (!liste) return;
    printf("[");
    for (const NoeudDouble *c = liste->tete; c != NULL; c = c->suivant) {
        printf("%s", c->valeur);
        if (c->suivant != NULL) printf(" <-> ");
    }
    printf("] (taille=%zu)\n", liste->taille);
}
