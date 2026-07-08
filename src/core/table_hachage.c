/*
 * table_hachage.c - Tableau dynamique + assemblage (Brique 3)
 *
 * Voir table_hachage.h pour la note de conception (deux tableaux de
 * chaînage séparés : un pour les chaînes, un pour les listes).
 */

#include <stdbool.h>
#include "table_hachage.h"
#include "hachage.h"

/* =========================================================================
 * Index de hachage
 * ========================================================================= */

static size_t th_index(const TableHachage *table, const char *cle)
{
    return (size_t)(hash_djb2(cle) % (unsigned long)table->taille);
}

/* =========================================================================
 * Helpers internes pour buckets_listes (NoeudListeIndex)
 * ========================================================================= */

static NoeudListeIndex *trouver_liste_index(NoeudListeIndex *tete, const char *cle)
{
    for (NoeudListeIndex *n = tete; n != NULL; n = n->suivant) {
        if (strcmp(n->cle, cle) == 0) return n;
    }
    return NULL;
}

/* Insère un nouveau maillon en tête. Prend possession de `liste`.
 * En cas d'échec d'allocation, libère `liste` pour ne pas fuiter et
 * retourne la tête inchangée. */
static NoeudListeIndex *inserer_liste_index(NoeudListeIndex *tete, const char *cle, ListeDouble *liste)
{
    NoeudListeIndex *n = malloc(sizeof(NoeudListeIndex));
    if (n == NULL) {
        ld_liberer(liste);
        return tete;
    }
    n->cle = strdup(cle);
    if (n->cle == NULL) {
        free(n);
        ld_liberer(liste);
        return tete;
    }
    n->liste = liste;
    n->suivant = tete;
    return n;
}

/* Retire (et libère complètement, clé + liste) le maillon associé à
 * `cle`, s'il existe. Retourne true si un maillon a été supprimé. */
static bool retirer_de_liste_index(NoeudListeIndex **tete, const char *cle)
{
    NoeudListeIndex *precedent = NULL;
    NoeudListeIndex *courant = *tete;

    while (courant != NULL) {
        if (strcmp(courant->cle, cle) == 0) {
            if (precedent == NULL) {
                *tete = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            free(courant->cle);
            ld_liberer(courant->liste);
            free(courant);
            return true;
        }
        precedent = courant;
        courant = courant->suivant;
    }
    return false;
}

/* =========================================================================
 * Redimensionnement (maîtrise du facteur de charge)
 * ========================================================================= */

static void th_redimensionner(TableHachage *table)
{
    size_t nouvelle_taille = table->taille * 2;

    NoeudSimple **nouveaux_chaines = calloc(nouvelle_taille, sizeof(NoeudSimple *));
    NoeudListeIndex **nouveaux_listes = calloc(nouvelle_taille, sizeof(NoeudListeIndex *));
    if (nouveaux_chaines == NULL || nouveaux_listes == NULL) {
        /* Échec silencieux : on continue avec l'ancienne taille plutôt
         * que de planter sur une opération SET/LPUSH qui, elle,
         * réussissait. */
        free(nouveaux_chaines);
        free(nouveaux_listes);
        return;
    }

    /* Rehacher les chaînes : on déplace les noeuds existants, on ne
     * réalloue rien (pas de duplication de clé/valeur). */
    for (size_t i = 0; i < table->taille; i++) {
        NoeudSimple *courant = table->buckets_chaines[i];
        while (courant != NULL) {
            NoeudSimple *suivant = courant->suivant;
            size_t nouvel_idx = (size_t)(hash_djb2(courant->cle) % (unsigned long)nouvelle_taille);
            courant->suivant = nouveaux_chaines[nouvel_idx];
            nouveaux_chaines[nouvel_idx] = courant;
            courant = suivant;
        }
    }

    /* Rehacher les listes, même principe. */
    for (size_t i = 0; i < table->taille; i++) {
        NoeudListeIndex *courant = table->buckets_listes[i];
        while (courant != NULL) {
            NoeudListeIndex *suivant = courant->suivant;
            size_t nouvel_idx = (size_t)(hash_djb2(courant->cle) % (unsigned long)nouvelle_taille);
            courant->suivant = nouveaux_listes[nouvel_idx];
            nouveaux_listes[nouvel_idx] = courant;
            courant = suivant;
        }
    }

    free(table->buckets_chaines);
    free(table->buckets_listes);
    table->buckets_chaines = nouveaux_chaines;
    table->buckets_listes = nouveaux_listes;
    table->taille = nouvelle_taille;
}

static void th_redimensionner_si_necessaire(TableHachage *table)
{
    double facteur = (double)table->nb_cles / (double)table->taille;
    if (facteur > TH_FACTEUR_CHARGE_MAX) {
        th_redimensionner(table);
    }
}

/* =========================================================================
 * Cycle de vie
 * ========================================================================= */

TableHachage *th_creer(size_t taille_initiale)
{
    if (taille_initiale == 0) taille_initiale = TH_TAILLE_INITIALE;

    TableHachage *table = malloc(sizeof(TableHachage));
    if (table == NULL) return NULL;

    table->buckets_chaines = calloc(taille_initiale, sizeof(NoeudSimple *));
    table->buckets_listes = calloc(taille_initiale, sizeof(NoeudListeIndex *));
    if (table->buckets_chaines == NULL || table->buckets_listes == NULL) {
        free(table->buckets_chaines);
        free(table->buckets_listes);
        free(table);
        return NULL;
    }

    table->taille = taille_initiale;
    table->nb_cles = 0;
    return table;
}

void th_liberer(TableHachage *table)
{
    if (table == NULL) return;

    for (size_t i = 0; i < table->taille; i++) {
        ns_liberer(table->buckets_chaines[i]);

        NoeudListeIndex *courant = table->buckets_listes[i];
        while (courant != NULL) {
            NoeudListeIndex *suivant = courant->suivant;
            free(courant->cle);
            ld_liberer(courant->liste);
            free(courant);
            courant = suivant;
        }
    }
    free(table->buckets_chaines);
    free(table->buckets_listes);
    free(table);
}

/* =========================================================================
 * Chaînes : SET / GET / DEL
 * ========================================================================= */

ar_status_t th_set(TableHachage *table, const char *cle, const char *valeur)
{
    if (table == NULL || cle == NULL || valeur == NULL) return AR_ERR;

    size_t idx = th_index(table, cle);

    /* Si la clé existait comme Liste, on la remplace par une chaîne */
    if (retirer_de_liste_index(&table->buckets_listes[idx], cle)) {
        table->nb_cles--;
    }

    int existait_deja = (ns_rechercher(table->buckets_chaines[idx], cle) != NULL);
    table->buckets_chaines[idx] = ns_inserer(table->buckets_chaines[idx], cle, valeur);
    if (!existait_deja) table->nb_cles++;

    th_redimensionner_si_necessaire(table);
    return AR_OK;
}

ar_status_t th_get(TableHachage *table, const char *cle, const char **valeur_out)
{
    if (table == NULL || cle == NULL || valeur_out == NULL) return AR_ERR;

    size_t idx = th_index(table, cle);
    const char *v = ns_rechercher(table->buckets_chaines[idx], cle);
    if (v == NULL) return AR_NOTFOUND;

    *valeur_out = v;
    return AR_OK;
}

ar_status_t th_del(TableHachage *table, const char *cle)
{
    if (table == NULL || cle == NULL) return AR_ERR;

    size_t idx = th_index(table, cle);

    if (ns_rechercher(table->buckets_chaines[idx], cle) != NULL) {
        table->buckets_chaines[idx] = ns_supprimer(table->buckets_chaines[idx], cle);
        table->nb_cles--;
        return AR_OK;
    }

    if (retirer_de_liste_index(&table->buckets_listes[idx], cle)) {
        table->nb_cles--;
        return AR_OK;
    }

    return AR_NOTFOUND;
}

/* =========================================================================
 * Listes : LPUSH / RPUSH / LPOP / RPOP
 * ========================================================================= */

ar_status_t th_lpush(TableHachage *table, const char *cle, const char *valeur)
{
    if (table == NULL || cle == NULL || valeur == NULL) return AR_ERR;

    size_t idx = th_index(table, cle);

    if (ns_rechercher(table->buckets_chaines[idx], cle) != NULL) {
        return AR_EXISTS; /* la clé existe déjà comme chaîne */
    }

    NoeudListeIndex *entree = trouver_liste_index(table->buckets_listes[idx], cle);
    if (entree == NULL) {
        ListeDouble *nouvelle = ld_creer();
        if (nouvelle == NULL) return AR_NOMEM;
        ld_push_front(nouvelle, valeur);
        table->buckets_listes[idx] = inserer_liste_index(table->buckets_listes[idx], cle, nouvelle);
        table->nb_cles++;
    } else {
        ld_push_front(entree->liste, valeur);
    }

    th_redimensionner_si_necessaire(table);
    return AR_OK;
}

ar_status_t th_rpush(TableHachage *table, const char *cle, const char *valeur)
{
    if (table == NULL || cle == NULL || valeur == NULL) return AR_ERR;

    size_t idx = th_index(table, cle);

    if (ns_rechercher(table->buckets_chaines[idx], cle) != NULL) {
        return AR_EXISTS;
    }

    NoeudListeIndex *entree = trouver_liste_index(table->buckets_listes[idx], cle);
    if (entree == NULL) {
        ListeDouble *nouvelle = ld_creer();
        if (nouvelle == NULL) return AR_NOMEM;
        ld_push_back(nouvelle, valeur);
        table->buckets_listes[idx] = inserer_liste_index(table->buckets_listes[idx], cle, nouvelle);
        table->nb_cles++;
    } else {
        ld_push_back(entree->liste, valeur);
    }

    th_redimensionner_si_necessaire(table);
    return AR_OK;
}

ar_status_t th_lpop(TableHachage *table, const char *cle, char **valeur_out)
{
    if (table == NULL || cle == NULL || valeur_out == NULL) return AR_ERR;

    size_t idx = th_index(table, cle);
    NoeudListeIndex *entree = trouver_liste_index(table->buckets_listes[idx], cle);
    if (entree == NULL) return AR_NOTFOUND;

    char *v = ld_pop_front(entree->liste);
    if (v == NULL) return AR_NOTFOUND; /* liste vide */
    *valeur_out = v;

    if (ld_est_vide(entree->liste)) {
        retirer_de_liste_index(&table->buckets_listes[idx], cle);
        table->nb_cles--;
    }
    return AR_OK;
}

ar_status_t th_rpop(TableHachage *table, const char *cle, char **valeur_out)
{
    if (table == NULL || cle == NULL || valeur_out == NULL) return AR_ERR;

    size_t idx = th_index(table, cle);
    NoeudListeIndex *entree = trouver_liste_index(table->buckets_listes[idx], cle);
    if (entree == NULL) return AR_NOTFOUND;

    char *v = ld_pop_back(entree->liste);
    if (v == NULL) return AR_NOTFOUND;
    *valeur_out = v;

    if (ld_est_vide(entree->liste)) {
        retirer_de_liste_index(&table->buckets_listes[idx], cle);
        table->nb_cles--;
    }
    return AR_OK;
}
