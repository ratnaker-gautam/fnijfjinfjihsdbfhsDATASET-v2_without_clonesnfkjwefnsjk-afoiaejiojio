//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the Interactive C Periodic Table!\n");
    printf("----------------------------------------\n");

    // Create a 2D array to store the periodic table data
    char **table = (char **)malloc(18 * sizeof(char *));
    for (int i = 0; i < 18; i++)
    {
        table[i] = (char *)malloc(20 * sizeof(char));
    }

    // Populate the table with data
    table[0][0] = 'H';
    table[0][1] = 'He';
    table[1][0] = 'Li';
    table[2][0] = 'Be';
    table[3][0] = 'Na';
    table[4][0] = 'Mg';
    table[5][0] = 'Al';
    table[6][0] = 'Si';
    table[7][0] = 'Ar';
    table[8][0] = 'K';
    table[9][0] = 'Ca';
    table[10][0] = 'Sc';
    table[11][0] = 'Ti';
    table[12][0] = 'V';
    table[13][0] = 'Cr';
    table[14][0] = 'Mn';
    table[15][0] = 'Fe';
    table[16][0] = 'Co';
    table[17][0] = 'Ni';

    // Print the table
    for (int i = 0; i < 18; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }

    // Free the memory allocated for the table
    for (int i = 0; i < 18; i++)
    {
        free(table[i]);
    }
    free(table);

    return 0;
}