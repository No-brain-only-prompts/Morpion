#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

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
            if (grille[i][j] == 'X') {
                printf("|    \033[31mX\033[0m    ");
            }
            else if (grille[i][j] == 'O') {
                printf("|    \033[34mO\033[0m    ");
            }
            else {
                printf("|    .    ");
            }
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


void demander_nom(char nom[30]) {
    char saisie[100];
    while (1) {
        scanf("%99s", saisie);
        if (strlen(saisie) < 30) {
            strcpy(nom, saisie);
            return;
        }
        printf("Erreur ! Le nom doit contenir moins de 30 caracteres.\n");
        printf("Veuillez reessayer : ");
    }
}


void demander_coordonnees(int *x, int *y) {
    while (1) {
        printf("Entrez X Y (ex: 1 2) : ");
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


int choisir_coup_ia(char grille[3][3]) {
    int x, y;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grille[i][j] == '.') {
                grille[i][j] = 'O';
                if (verifier_victoire(grille, 'O')) {
                    grille[i][j] = '.';
                    return i * 3 + j;
                }
                grille[i][j] = '.';
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grille[i][j] == '.') {
                grille[i][j] = 'X';

                if (verifier_victoire(grille, 'X')) {
                    grille[i][j] = '.';
                    return i * 3 + j;
                }

                grille[i][j] = '.';
            }
        }
    }
    if (grille[1][1] == '.') {
        return 4;
    }
    int coins[] = {0, 2, 6, 8};
    for (int i = 0; i < 4; i++) {
        int position = rand() % 4;
        x = coins[position] % 3;
        y = coins[position] / 3;
        if (grille[y][x] == '.') {
            return y * 3 + x;
        }
    }
    do {
        x = rand() % 3;
        y = rand() % 3;
    } while (grille[y][x] != '.');
    return y * 3 + x;
}


void jeu_joueur(void) {
    struct Joueur Joueur_1;
    struct Joueur Joueur_2;
    char grille[3][3];
    int x, y;
    int tour = 1;
    printf("Nom du premier joueur : ");
    demander_nom(Joueur_1.nom);
    printf("Nom du second joueur : ");
    demander_nom(Joueur_2.nom);
    int random = rand() % 2;
    if (random == 0) {
        Joueur_1.caractere = 'X';
        Joueur_2.caractere = 'O';
    }
    else {
        Joueur_1.caractere = 'O';
        Joueur_2.caractere = 'X';
    }
    printf("%s jouera avec %c\n", Joueur_1.nom, Joueur_1.caractere);
    printf("%s jouera avec %c\n", Joueur_2.nom, Joueur_2.caractere);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grille[i][j] = '.';
        }
    }
    while (1) {
        afficher_tableau(grille);
        if (tour == 1) {
            printf("Tour de %s (%c)\n", Joueur_1.nom, Joueur_1.caractere);
        }
        else {
            printf("Tour de %s (%c)\n", Joueur_2.nom, Joueur_2.caractere);
        }
        do {
            demander_coordonnees(&x, &y);
            if (grille[y-1][x-1] != '.') {
                printf("Cette case est deja occupee !\n");
            }
        } while (grille[y-1][x-1] != '.');
        if (tour == 1) {
            grille[y-1][x-1] = Joueur_1.caractere;

            if (verifier_victoire(grille, Joueur_1.caractere)) {
                afficher_tableau(grille);
                printf("%s a gagne !\n", Joueur_1.nom);
                break;
            }
            tour = 2;
        }
        else {
            grille[y-1][x-1] = Joueur_2.caractere;
            if (verifier_victoire(grille, Joueur_2.caractere)) {
                afficher_tableau(grille);
                printf("%s a gagne !\n", Joueur_2.nom);
                break;
            }
            tour = 1;
        }
        if (tableau_plein(grille)) {
            afficher_tableau(grille);
            printf("Match nul !\n");
            break;
        }
    }
}


void jeu_ia(int difficulte) {
    struct Joueur Joueur_1;
    struct Joueur IA;
    char grille[3][3];
    int x, y;
    printf("Entrez votre nom : ");
    demander_nom(Joueur_1.nom);
    Joueur_1.caractere = 'X';
    IA.caractere = 'O';
    printf("%s jouera avec X\n", Joueur_1.nom);
    printf("L'IA jouera avec O\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grille[i][j] = '.';
        }
    }
    while (1) {
        afficher_tableau(grille);
        printf("Tour de %s (%c)\n", Joueur_1.nom, Joueur_1.caractere);
        do {
            demander_coordonnees(&x, &y);
            if (grille[y-1][x-1] != '.') {
                printf("Cette case est deja occupee !\n");
            }
        } while (grille[y-1][x-1] != '.');
        grille[y-1][x-1] = Joueur_1.caractere;
        if (verifier_victoire(grille, Joueur_1.caractere)) {
            afficher_tableau(grille);
            printf("%s a gagne !\n", Joueur_1.nom);
            break;
        }
        if (tableau_plein(grille)) {
            afficher_tableau(grille);
            printf("Match nul !\n");
            break;
        }
        printf("L'IA joue...\n");
        if (difficulte == 1) {
            do {
                x = rand() % 3;
                y = rand() % 3;
            } while (grille[y][x] != '.');
        }
        else {
            int position = choisir_coup_ia(grille);
            x = position % 3;
            y = position / 3;
        }
        grille[y][x] = IA.caractere;
        printf("L'IA a joue en X = %d, Y = %d\n", x + 1, y + 1);
        if (verifier_victoire(grille, IA.caractere)) {
            afficher_tableau(grille);
            printf("L'IA a gagne !\n");
            break;
        }
        if (tableau_plein(grille)) {
            afficher_tableau(grille);
            printf("Match nul !\n");
            break;
        }
    }
}
