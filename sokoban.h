#ifndef __SOKOBAN_H__
#define __SOKOBAN_H__

struct co {
    int coU_y;
    int coU_x;
    int coB_y;
    int coB_x;
    int coA_y;
    int coA_x;
};

typedef struct co coords;

void gamefield(char **tab);
void coordsU(coords * coU);
void coordsB(coords * coB);
void coordsA(coords * coA);
int check_borders(int box_new_x, int box_new_y);
int check_win(coords coB, coords coA);


#endif