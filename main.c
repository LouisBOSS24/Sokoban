#include <stdio.h>
#include <stdlib.h>   
#include <string.h> 
#include "sokoban.h"
#include <time.h>


int main()
{
    srand(time(NULL));
    int K = 0;
    char ** tab_sk = malloc(9 * sizeof(*tab_sk)); 
    tab_sk[8] = NULL;
    while (K < 8)
    {
        tab_sk[K] = malloc(9 * sizeof(char)); 
        tab_sk[K][8] = '\0';
        K++;
    }
    
    int i = 0;  
    while (i < 8)
    {
        int j = 0;
        while (j < 8)          
        {
            tab_sk[i][j] = ' ';
            j++;
        }
        i++;
    }
    
    coords coU;
    coordsU(&coU);
    coords coB;
    coordsB(&coB);
    coords coA;
    coordsA(&coA);
    char direction;
    int win = 0;

    printf("Bienvenue dans le jeu du Sokoban !\n");
    tab_sk[coA.coA_y][coA.coA_x] = '.';
    
    tab_sk[coB.coB_y][coB.coB_x] = 'X';
       
    tab_sk[coU.coU_y][coU.coU_x] = 'o';
    printf("Joueur : %d %d\n", coU.coU_y, coU.coU_x);
    printf("Boîte : %d %d\n", coB.coB_y, coB.coB_x);
    printf("Arrivée : %d %d\n", coA.coA_y, coA.coA_x);
    gamefield(tab_sk);
    FILE *fp = fopen("end.txt", "w+");

    while (win == 0)
    {
        int old_y = coU.coU_y;
        int old_x = coU.coU_x;
        int new_y = old_y;
        int new_x = old_x;

        printf("Choisissez une direction (z: haut, s: bas, q: gauche, d: droite) :\n");
        scanf(" %c", &direction);
    
        if (direction == 'z')
        {
            new_y= old_y - 1;
        }
        else if (direction == 's')
        {
            new_y = old_y + 1;
        }
        else if (direction == 'q')
        {
            new_x = old_x - 1;
        }
        else if (direction == 'd')
        {
            new_x = old_x + 1;
        }
        else
        {
            printf("Direction invalide ! Veuillez réessayer.\n");
            continue;
        }

        if (new_y < 0 || new_y > 7 || new_x < 0 || new_x > 7)
        {
            printf("Vous ne pouvez pas avancer plus\n");
            win = 2;
            break;
        }

        if (tab_sk[new_y][new_x] == 'X')
        {
            int box_new_y = new_y;
            int box_new_x = new_x;

            if (direction == 'z')
            {
                box_new_y--;
            }
            else if (direction == 's')
            {
                box_new_y++;
            }
            else if (direction == 'q')
            {
                box_new_x--;
            }
            else if (direction == 'd')
            {
                box_new_x++;
            }
            win = check_borders(box_new_x, box_new_y);
            if (win == 2) 
            {
                break;
            }

            tab_sk[coB.coB_y][coB.coB_x] = ' ';
            tab_sk[box_new_y][box_new_x] = 'X';
            coB.coB_y = box_new_y;
            coB.coB_x = box_new_x;

            win = check_win(coB, coA);
            if (win == 1) 
            {
                break;
            }
        }

        tab_sk[old_y][old_x] = ' ';
        coU.coU_y = new_y;
        coU.coU_x = new_x;
        tab_sk[coU.coU_y][coU.coU_x] = 'o';
        printf("Joueur : %d %d\n", coU.coU_y, coU.coU_x);
        printf("Boîte : %d %d\n", coB.coB_y, coB.coB_x);
        printf("Arrivée : %d %d\n", coA.coA_y, coA.coA_x);
        gamefield(tab_sk);
    }
    
    fprintf(fp, "Joueur : %d %d\n", coU.coU_y, coU.coU_x);
    fprintf(fp, "Boîte : %d %d\n", coB.coB_y, coB.coB_x);
    fprintf(fp, "Arrivée : %d %d\n", coA.coA_y, coA.coA_x);
    gamefield(tab_sk);

    if (win == 1)
    {
        printf("Bravo ! Vous avez gagné !\n");
        fprintf(fp, "##########\n");
        int y = 0;
        while (y < 8)
        {
            fprintf(fp, "#");
            int x = 0;
            while (x < 8)
            {
                if (y == coU.coU_y && x == coU.coU_x) 
                {
                    fprintf(fp, "o");
                }
                else if (y == coB.coB_y && x == coB.coB_x) 
                {
                    fprintf(fp, "X");
                }
                else if (y == coA.coA_y && x == coA.coA_x) 
                {
                    fprintf(fp, "."); 
                }
                else
                {
                    fprintf(fp, " "); 
                }
                x++;
            }
            fprintf(fp, "#\n");
            y++;
        }
        fprintf(fp, "##########\n");
        exit(0);
        
    }
    else if (win == 2)
    {
        printf("Vous avez perdu !\n");
        fprintf(fp, "##########\n");
        int y = 0;
        while (y < 8)
        {
            fprintf(fp, "#");
            int x = 0;
            while (x < 8)
            {
                if (y == coU.coU_y && x == coU.coU_x) 
                {
                    fprintf(fp, "o");
                }
                else if (y == coB.coB_y && x == coB.coB_x) 
                {
                    fprintf(fp, "X");
                }
                else if (y == coA.coA_y && x == coA.coA_x) 
                {
                    fprintf(fp, "."); 
                }
                else
                {
                    fprintf(fp, " "); 
                }
                x++;
            }
            fprintf(fp, "#\n");
            y++;
        }
        fprintf(fp, "##########\n");
        exit(0);
        
    }
    free(tab_sk);
    fclose(fp);
}