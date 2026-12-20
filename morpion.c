#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Joueur { // Structure pour les différents joueurs
  char nom[30];
    char caractere;
};

void init_tableau() {
    printf("          X = 1     X = 2     X = 3\n");
    for (int i = 0; i < 3; i++) {
        printf("       +---------+---------+---------+\n");
        printf("Y = %d  ", i + 1);
        for (int j = 0; j < 3; j++) {
            printf("|    .    ");
        }
        printf("|\n");
    }
    printf("       +---------+---------+---------+\n");
}


void afficher_tableau(char grille[3][3]) {
    printf("\n          X = 1     X = 2     X = 3\n");
    for (int i = 0; i < 3; i++) {
        printf("       +---------+---------+---------+\n");
        printf("Y = %d  ", i + 1);
        for (int j = 0; j < 3; j++) {
            printf("|    %c    ", grille[i][j]);
        }
        printf("|\n");
    }
    printf("       +---------+---------+---------+\n\n");
}


int tableau_plein(char grille[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grille[i][j] == '.') {
                return 0;
            }
        }
    }
    return 1;
}


void demander_coordonnees(int *x, int *y) {
    while (1) {
        printf("Entrez X et Y (ex: 1 2) : ");
        if (scanf("%d %d", x, y) != 2) {
            printf("Erreur ! Veuillez entrer deux nombres.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
        else if (*x < 1 || *x > 3 || *y < 1 || *y > 3) {
            printf("Coordonnees invalides !\n");
        }
        else {
            return;
        }
    }
}


int verifier_victoire(char grille[3][3], char caractere) {

    for (int i = 0; i < 3; i++) {
        if (grille[i][0] == caractere &&
            grille[i][1] == caractere &&
            grille[i][2] == caractere) {
            return 1;
            }

        if (grille[0][i] == caractere &&
            grille[1][i] == caractere &&
            grille[2][i] == caractere) {
            return 1;
            }
    }

    if (grille[0][0] == caractere &&
        grille[1][1] == caractere &&
        grille[2][2] == caractere) {
        return 1;
        }

    if (grille[0][2] == caractere &&
        grille[1][1] == caractere &&
        grille[2][0] == caractere) {
        return 1;
        }

    return 0;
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

