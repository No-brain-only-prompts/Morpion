#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Joueur { // Structure pour les différents joueurs
  char nom[30];
    char caractere;
};

void init_tableau() {
    // Boucle pour coordonées de X
    for (int j = 0; j < 3; j++) {
        printf("    X = %d", j+1);
    }
    printf("\n");

    for (int i = 0; i < 3; i++) { // Boucle pour créer le tableau
        printf(" +--------+--------+--------+\n");
        for (int j = 0; j < 3; j++) {
            printf(" |   .   ", j+1);
        }
        printf(" | Y = %d \n", i+1); // Dernière colonne affichage des coordonées de Y
    }
    printf(" +--------+--------+--------+\n");
}

int main(void) {
    int choix;

    struct Joueur Joueur_1;
    struct Joueur Joueur_2;

    srand(time(NULL));
    int random = rand() % 2;

    printf("Bienvenue sur Tic Tac Toe!\n");
    printf("1. Joueur contre joueur\n");
    printf("2. Joueur contre IA\n");
    printf("3. Regles\n");
    printf("4. Quitter\n");
    printf("Entrez votre choix: ");
    scanf("%d", &choix);

    while (choix < 1 || choix > 4) {
        printf("Erreur veuillez réessayer !\n");
        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre IA\n");
        printf("3. Regles\n");
        printf("4. Quitter\n");
        printf("Entrez votre choix: ");
        scanf("%d", &choix);
    }

    switch (choix) {
        case 1:
            printf("Veuillez entrer le nom du premier joueur\n");
            scanf("%s", Joueur_1.nom);

            printf("Veuillez entrer le nom du second joueur\n");
            scanf("%s", Joueur_2.nom);

            if (random == 0) {
                Joueur_1.caractere = 'X';
                Joueur_2.caractere = 'O';
            }

            else {
                Joueur_1.caractere = 'O';
                Joueur_2.caractere = 'X';
            }

            printf("Nom du joueurs 1 %s \n", Joueur_1.nom);
            printf("Nom du joueurs 2 %s \n", Joueur_2.nom);

            init_tableau();
            break;

        case 2:
            printf("Veuillez entrer le nom du premier joueur\n");
            scanf("%s", Joueur_1.nom);

            printf("Nom du joueurs 1 %s \n", Joueur_1.nom);
            break;

        case 3:
            printf("ECRIRE PARAMETRE\n");
            break;


        case 4:
            return 0;
            break;
    }
}

