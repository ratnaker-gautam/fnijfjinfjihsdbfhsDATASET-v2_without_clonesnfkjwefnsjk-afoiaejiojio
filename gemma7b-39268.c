//Gemma-7B DATASET v1.0 Category: Table Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

void play_c_table_game()
{
    // Create a 5x5 grid of squares
    int grid[5][5] = {{0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0}};

    // Place the queen in the center of the grid
    grid[2][2] = 1;

    // Print the grid
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }

    // Check if the queen is under attack
    int under_attack = 0;

    // Check the rows
    for (int r = 0; r < 5; r++)
    {
        if (grid[r][0] == 1 || grid[r][1] == 1 || grid[r][2] == 1 || grid[r][3] == 1 || grid[r][4] == 1)
        {
            under_attack = 1;
        }
    }

    // Check the columns
    for (int c = 0; c < 5; c++)
    {
        if (grid[0][c] == 1 || grid[1][c] == 1 || grid[2][c] == 1 || grid[3][c] == 1 || grid[4][c] == 1)
        {
            under_attack = 1;
        }
    }

    // Check the diagonals
    if (grid[0][0] == 1 || grid[1][1] == 1 || grid[2][2] == 1 || grid[3][3] == 1 || grid[4][4] == 1)
    {
        under_attack = 1;
    }

    // If the queen is under attack, print "Under attack!"
    if (under_attack)
    {
        printf("Under attack!");
    }
    else
    {
        printf("Safe!");
    }
}

int main()
{
    play_c_table_game();

    return 0;
}