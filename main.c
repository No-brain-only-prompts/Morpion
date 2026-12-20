
#include "morpion.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main(void) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hConsole, &mode);
    SetConsoleMode(hConsole, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    int choix;
    srand(time(NULL));
    while (1) {
        do {
            printf("\nBienvenue sur Tic Tac Toe!\n\n");
            printf("1. Joueur contre joueur\n");
            printf("2. Joueur contre IA\n");
            printf("3. Quitter\n\n");
            printf("Entrez votre choix : ");
            if (scanf("%d", &choix) != 1) {
                printf("Erreur ! Veuillez entrer un nombre.\n\n");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                choix = 0;
            }
            else if (choix < 1 || choix > 3) {
                printf("Choix invalide !\n");
            }
        } while (choix < 1 || choix > 3);
        switch (choix) {
            case 1:
                jeu_joueur();
                break;
            case 2: {
                int difficulte;
                printf("\nChoisissez la difficulte :\n\n");
                printf("1. Facile\n");
                printf("2. Moyen\n\n");
                printf("Votre choix : ");
                while (scanf("%d", &difficulte) != 1 ||
                    difficulte < 1 || difficulte > 2) {
                    printf("Choix invalide. Entrez 1 ou 2 : ");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
                jeu_ia(difficulte);
                break;
            }
            case 3:
                printf("Au revoir !\n");
                return 0;
        }
    }
    return 0;
}
