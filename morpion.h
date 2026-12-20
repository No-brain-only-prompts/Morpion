#ifndef MORPION_H
#define MORPION_H

// Structure des joueurs
struct Joueur {
    char nom[30];
    char caractere;
};

// Fonctions d'affichage
void init_tableau(void);
void afficher_tableau(char grille[3][3]);

// Fonctions de verification
int verifier_victoire(char grille[3][3], char caractere);
int tableau_plein(char grille[3][3]);

// Fonction de saisie
void demander_coordonnees(int *x, int *y);
int choisir_coup_ia(char grille[3][3]);

// Fonctions de jeu
void jeu_joueur(void);
void jeu_ia(int difficulte);

#endif

