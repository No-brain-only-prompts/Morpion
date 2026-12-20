#include "morpion.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int choix;
    srand(time(NULL));
    printf("Bienvenue sur Tic Tac Toe!\n\n");
    printf("1. Joueur contre joueur\n");
    printf("2. Joueur contre IA\n");
    printf("3. Quitter\n");
    printf("\nEntrez votre choix : ");
    scanf("%d", &choix);
    while (choix < 1 || choix > 3) {
        printf("Choix invalide ! Veuillez reessayer.\n");
        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre IA\n");
        printf("3. Quitter\n");
        printf("\nEntrez votre choix : ");
        scanf("%d", &choix);
    }
    switch (choix) {
        case 1:
            jeu_joueur();
            break;
        case 2:
            jeu_ia();
            break;
        case 3:
            printf("Au revoir !\n");
            return 0;
    }
    return 0;
}
