#include <stdio.h>
#include <stdlib.h> 
#include "sokoban.h"         // Inclusion des bibliothèques standard   

void gamefield(char **tab)
{
    printf("##########\n");
    printf("#%c%c%c%c%c%c%c%c#\n",tab[0][0],tab[0][1],tab[0][2],tab[0][3],tab[0][4],tab[0][5],tab[0][6],tab[0][7]);
    printf("#%c%c%c%c%c%c%c%c#\n",tab[1][0],tab[1][1],tab[1][2],tab[1][3],tab[1][4],tab[1][5],tab[1][6],tab[1][7]);           // Affichage de la grille
    printf("#%c%c%c%c%c%c%c%c#\n",tab[2][0],tab[2][1],tab[2][2],tab[2][3],tab[2][4],tab[2][5],tab[2][6],tab[2][7]);
    printf("#%c%c%c%c%c%c%c%c#\n",tab[3][0],tab[3][1],tab[3][2],tab[3][3],tab[3][4],tab[3][5],tab[3][6],tab[3][7]);
    printf("#%c%c%c%c%c%c%c%c#\n",tab[4][0],tab[4][1],tab[4][2],tab[4][3],tab[4][4],tab[4][5],tab[4][6],tab[4][7]);
    printf("#%c%c%c%c%c%c%c%c#\n",tab[5][0],tab[5][1],tab[5][2],tab[5][3],tab[5][4],tab[5][5],tab[5][6],tab[5][7]);
    printf("#%c%c%c%c%c%c%c%c#\n",tab[6][0],tab[6][1],tab[6][2],tab[6][3],tab[6][4],tab[6][5],tab[6][6],tab[6][7]);
    printf("#%c%c%c%c%c%c%c%c#\n",tab[7][0],tab[7][1],tab[7][2],tab[7][3],tab[7][4],tab[7][5],tab[7][6],tab[7][7]);
    printf("##########\n");
    
}

void coordsU(coords * coU)
{
    coU->coU_y = rand() % 7;
    coU->coU_x = rand() % 7;
}

void coordsB(coords * coB)
{
    coB->coB_y = rand() % 6 + 1;
    coB->coB_x = rand() % 6 + 1;
}

void coordsA(coords * coA)
{
    coA->coA_y = rand() % 6 + 1;
    coA->coA_x = rand() % 6 + 1;
}

int check_borders(int box_new_x, int box_new_y)
{
    if (box_new_y <= 0 || box_new_y >= 7 || box_new_x <= 0 || box_new_x >= 7)
    {
        printf("Vous ne pouvez pas avancer plus\n");
        return 2;
    }
    else
    {
        return 0;
    }
}

int check_win(coords coB, coords coA)
{
    if (coA.coA_y ==coB.coB_y && coA.coA_x == coB.coB_x)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
