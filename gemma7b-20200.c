//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 17
#define COLS 18

char **table = NULL;

void drawTable()
{
    table = (char **)malloc(ROWS * sizeof(char *));
    for(int r = 0; r < ROWS; r++)
    {
        table[r] = (char *)malloc(COLS * sizeof(char));
        for(int c = 0; c < COLS; c++)
        {
            table[r][c] = ' ';
        }
    }

    table[0][0] = 'H';
    table[0][1] = 'He';
    table[0][2] = 'Li';

    table[1][0] = 'Be';
    table[1][1] = 'Na';

    table[2][0] = 'Mg';
    table[2][1] = 'Al';

    table[3][0] = 'Si';
    table[3][1] = 'P';

    table[4][0] = 'S';
    table[4][1] = 'Cl';

    table[5][0] = 'Ar';

    table[6][0] = 'K';
    table[6][1] = 'Ca';

    table[7][0] = 'Sc';
    table[7][1] = 'Ti';

    table[8][0] = 'V';
    table[8][1] = 'Cr';

    table[9][0] = 'Mn';
    table[9][1] = 'Fe';

    table[10][0] = 'Co';
    table[10][1] = 'Ni';

    table[11][0] = 'Cu';
    table[11][1] = 'Zn';

    table[12][0] = 'Ga';
    table[12][1] = 'As';

    table[13][0] = 'Se';
    table[13][1] = 'Br';

    table[14][0] = 'Kr';

    table[15][0] = 'Rb';
    table[15][1] = 'Sr';

    table[16][0] = 'Yb';
    table[16][1] = 'Zr';

    table[17][0] = 'U';

    for(int r = 0; r < ROWS; r++)
    {
        for(int c = 0; c < COLS; c++)
        {
            printf("%c ", table[r][c]);
        }
        printf("\n");
    }

    freeTable();
}

void freeTable()
{
    for(int r = 0; r < ROWS; r++)
    {
        free(table[r]);
    }
    free(table);
}

int main()
{
    drawTable();

    return 0;
}