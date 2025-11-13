#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bateau.h"

void initbateau(int bateaux[][2]) {
    srand(time(NULL));
    for (int bat = 0; bat < 3; bat++) {
        bateaux[bat][0] = rand() % 5;
        bateaux[bat][1] = rand() % 5;
        for (int dern = 0; dern < bat; dern++) {
            while ((bateaux[bat][0] == bateaux[dern][0]) &&
                   (bateaux[bat][1] == bateaux[dern][1])) {
                bateaux[bat][0] = rand() % 5;
                bateaux[bat][1] = rand() % 5;
            }
        }
    }
}

void tir_j1(int tir[2]) {
    printf("\nEntrez la ligne du tir : ");
    scanf("%d", &tir[0]);
    tir[0]--;
    printf("\nEntrez la colonne du tir : ");
    scanf("%d", &tir[1]);
    tir[1]--;
}

int touche(int tir[2], int bateaux[][2]) {
    for (int bat = 0; bat < 3; bat++) {
        if (tir[0] == bateaux[bat][0] && tir[1] == bateaux[bat][1]) {
            printf("****TOUCHE**** (%d,%d)\n", tir[0] + 1, tir[1] + 1);
            return 1;
        }
    }
    return 0;
}

void com(int tir[2], int bateaux[][2], int essai) {
    int ligne = 0, colonne = 0;
    for (int rang = 0; rang < 3; rang++) {
        if (bateaux[rang][0] == tir[0]) ligne++;
        if (bateaux[rang][1] == tir[1]) colonne++;
    }
    printf("\nessai %d:\nligne %d -> %d bateaux\ncolonne %d -> %d bateaux\n",
           essai, tir[0] + 1, ligne, tir[1] + 1, colonne);
}
