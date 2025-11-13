#include <stdio.h>
#include "plateau.h"
#include "bateau.h"
#include "jeu.h"

void demarrerJeu() {
    int plateau[5][5];
    int bateaux[3][2];
    int tir[2];
    int essais = 0, touches = 0;

    printf("\t******************************\n\t****Projet bataille navale****\n\t******************************\n");

    initplateau(plateau);
    initbateau(bateaux);

    do {
        afficheplateau(plateau);
        tir_j1(tir);
        essais++;
        if (touche(tir, bateaux)) {
            com(tir, bateaux, essais);
            touches++;
        } else {
            com(tir, bateaux, essais);
        }
        changeplateau(tir, bateaux, plateau);
    } while (touches != 3);

    printf("\n\n****GAGNE***, vous avez triomphé de l'ennemi en %d tirs\n", essais);
    afficheplateau(plateau);
}
