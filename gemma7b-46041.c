//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Create a 5x5 grid of numbers
    int grid[25] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                         11, 12, 13, 14, 15, 16, 17,
                         18, 19, 20, 21, 22, 23, 24, 25};

    // Shuffle the numbers in the grid
    for (int i = 0; i < 25; i++)
    {
        int r = rand() % 25;
        int temp = grid[i];
        grid[i] = grid[r];
        grid[r] = temp;
    }

    // Create a bingo card
    int card[5][5] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Mark the numbers on the bingo card
    for (int i = 0; i < 25; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (grid[i] == card[j][i])
            {
                card[j][i] = 1;
            }
        }
    }

    // Check if the player has won
    int won = 0;
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (card[i][j] == 1)
            {
                won = 1;
            }
        }
    }

    // Print the results
    if (won)
    {
        printf("You have won!");
    }
    else
    {
        printf("Sorry, you have not won.");
    }

    return 0;
}