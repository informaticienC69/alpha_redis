/*
 * hachage.h - Algorithme de hachage DJB2
 *
 * Rôle : transformer une clé (chaîne de caractères) en un entier
 * non signé servant d'index dans la table de hachage (Brique 3).
 *
 * Algorithme : DJB2 (Dan Bernstein)
 *   - Valeur initiale : 5381
 *   - Pour chaque caractère c : hash = hash * 33 + c
 *   - Opérations bit à bit simples → très rapide
 *   - Excellente distribution algorithmique
 */

#ifndef HACHAGE_H
#define HACHAGE_H

#include <stddef.h>   /* size_t */
#include "common.h"

/*
 * hash_djb2 — Calcule le hash DJB2 d'une chaîne de caractères.
 *
 * Garanties :
 *   - Déterministe : hash_djb2("mot") retourne TOUJOURS la même valeur.
 *   - Différents mots → valeurs (très probablement) différentes.
 *
 * Pour obtenir un index dans un tableau de taille N :
 *   size_t index = hash_djb2(cle) % N;
 */
unsigned long hash_djb2(const char *cle);

#endif /* HACHAGE_H */
