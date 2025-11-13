#include <stdio.h>
#include "plateau.h"
#include "bateau.h"

void initplateau(int plateau[][5]) {
    for (int ligne = 0; ligne < 5; ligne++)
        for (int colonne = 0; colonne < 5; colonne++)
            plateau[ligne][colonne] = -1;
}

void afficheplateau(int plateau[][5]) {
    printf("\t1 \t2 \t3 \t4 \t5\n");
    for (int ligne = 0; ligne < 5; ligne++) {
        printf("%d", ligne + 1);
        for (int colonne = 0; colonne < 5; colonne++) {
            if (plateau[ligne][colonne] == -1) printf("\tH");
            else if (plateau[ligne][colonne] == 0) printf("\tO");
            else if (plateau[ligne][colonne] == 1) printf("\tX");
        }
        printf("\n");
    }
}

void changeplateau(int tir[2], int bateaux[][2], int plateau[][5]) {
    if (touche(tir, bateaux))
        plateau[tir[0]][tir[1]] = 1;
    else
        plateau[tir[0]][tir[1]] = 0;
}
