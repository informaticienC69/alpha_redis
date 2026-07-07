/*
 * main.c - Point d'entrée de a-Redis
 *
 * École Supérieure Polytechnique de Dakar - DIC1 - Module ASD
 * Projet : a-Redis - Moteur de stockage NoSQL In-Memory
 *
 * Ce fichier sera complété au Jour 2 lors du branchement du CLI
 * sur le moteur. Pour l'instant, il sert de squelette de validation
 * que la fondation compile correctement.
 */

#include <stdio.h>
#include "common.h"

int main(void)
{
    printf("a-Redis v%s - Moteur de stockage NoSQL In-Memory\n", AR_VERSION);
    printf("ESP Dakar - DIC1 - Module ASD\n");
    printf("--------------------------------------------\n");
    printf("Fondation OK. Branchement CLI en cours...\n");

    /*
     * TODO Jour 2 :
     *   - Initialiser la table de hachage (Brique 3)
     *   - Lancer la boucle CLI (Membre 5)
     *   - Libérer toutes les ressources avant de quitter
     */

    return EXIT_SUCCESS;
}
