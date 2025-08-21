//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a 2D array to store the game board
    int board[6][6] = {{0, 1, 1, 0, 0, 0},
                              {1, 1, 1, 1, 0, 0},
                              {1, 0, 1, 0, 0, 0},
                              {0, 1, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0}};

    // Print the game board
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for (int generation = 0; generation < 10; generation++)
    {
        // Calculate the number of neighbors for each cell
        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 6; c++)
            {
                int neighbors = 0;
                // Check the cells to the north, south, east, and west
                if (r > 0) neighbors++;
                if (r < 5) neighbors++;
                if (c > 0) neighbors++;
                if (c < 5) neighbors++;

                // If the cell is alive and has less than two neighbors or is dead and has more than one neighbor, it dies
                if (board[r][c] && neighbors < 2) board[r][c] = 0;
                if (!board[r][c] && neighbors > 1) board[r][c] = 1;
            }
        }

        // Print the game board
        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 6; c++)
            {
                printf("%d ", board[r][c]);
            }
            printf("\n");
        }
    }

    return 0;
}