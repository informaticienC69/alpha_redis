/*
 * main.c - Point d'entrée de a-Redis
 *
 * École Supérieure Polytechnique de Dakar - DIC1 - Module ASD
 * Projet : a-Redis - Moteur de stockage NoSQL In-Memory
 *
 * Initialise la table de hachage puis lance la boucle CLI.
 * La table est libérée proprement avant de quitter (zéro fuite mémoire).
 */

#include <stdio.h>
#include "common.h"
#include "table_hachage.h"
#include "cli.h"

int main(void)
{
    printf("A-Redis v%s — Moteur de stockage NoSQL In-Memory\n", AR_VERSION);
    printf("ESP Dakar · DIC1 · Module ASD\n");
    printf("====================================================\n");

    /* Initialiser la table de hachage (Brique 3) */
    TableHachage *table = th_creer(0);
    if (table == NULL) {
        fprintf(stderr, "[a-Redis] ERREUR : impossible d'initialiser la table de hachage.\n");
        return EXIT_FAILURE;
    }

    /* Lancer la boucle CLI */
    cli_demarrer(table);

    /* Libérer toutes les ressources avant de quitter */
    th_liberer(table);

    return EXIT_SUCCESS;
}
