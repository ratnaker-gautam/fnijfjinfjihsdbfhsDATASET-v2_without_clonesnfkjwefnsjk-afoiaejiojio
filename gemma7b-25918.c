//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

int main() {

    system("clear");

    // Create a mathematic table to represent the C Periodic Table
    int table[17][18] = {{0}};

    // Label the columns
    table[0][0] = 'H';
    table[0][1] = 'Li';
    table[0][2] = 'Na';
    table[0][3] = 'K';
    table[0][4] = 'Rb';
    table[0][5] = 'Cs';
    table[0][6] = 'Fr';

    // Label the rows
    for (int i = 1; i <= 16; i++) {
        table[i][0] = i + 64;
    }

    // Fill the table with chemical symbols
    table[1][1] = 'He';
    table[2][1] = 'Be';
    table[3][1] = 'Na';
    table[4][1] = 'Mg';
    table[5][1] = 'Al';
    table[6][1] = 'Si';
    table[7][1] = 'Ar';
    table[8][1] = 'S';
    table[9][1] = 'Cl';
    table[10][1] = 'Ar';
    table[11][1] = 'Na';
    table[12][1] = 'Mg';
    table[13][1] = 'Al';
    table[14][1] = 'Si';
    table[15][1] = 'Br';
    table[16][1] = 'Kr';

    // Print the table
    for (int i = 0; i < 17; i++) {
        for (int j = 0; j < 18; j++) {
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }

    return 0;
}