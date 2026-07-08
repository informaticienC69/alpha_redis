/*
 * hachage.c - Implémentation de l'algorithme de hachage DJB2
 *
 * Algorithme créé par Dan Bernstein. Quelques lignes de code,
 * opérations bit à bit simples, excellente distribution.
 *
 * Formule : hash = hash * 33 + c
 * Équivalent bit à bit : hash = ((hash << 5) + hash) + c
 */

#include "hachage.h"

unsigned long hash_djb2(const char *cle)
{
    unsigned long hash = 5381;
    int c;

    while ((c = (unsigned char)*cle++)) {
        /* hash * 33 + c, via décalage de bits */
        hash = ((hash << 5) + hash) + c;
    }

    return hash;
}
