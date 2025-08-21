//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Gratitude Game of Life!\n");

    // Create a 2D array to store the game board
    int board[10][10] = {{0, 0, 1, 1, 0, 1, 0, 1, 0, 0},
                              {0, 1, 0, 1, 1, 1, 0, 0, 1, 0},
                              {1, 0, 1, 1, 0, 1, 1, 1, 0, 0},
                              {1, 0, 1, 1, 1, 0, 0, 1, 0, 0},
                              {0, 1, 0, 1, 1, 1, 0, 0, 1, 0},
                              {1, 0, 1, 1, 0, 1, 0, 1, 0, 0},
                              {0, 1, 0, 1, 1, 1, 0, 0, 1, 0},
                              {1, 0, 1, 1, 0, 1, 1, 1, 0, 0},
                              {0, 0, 1, 1, 0, 1, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
                              };

    // Print the game board
    for (int row = 0; row < 10; row++)
    {
        for (int col = 0; col < 10; col++)
        {
            printf("%d ", board[row][col]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for (int gen = 0; gen < 5; gen++)
    {
        // Calculate the number of neighbors for each cell
        for (int row = 0; row < 10; row++)
        {
            for (int col = 0; col < 10; col++)
            {
                int neighbors = 0;
                // Check the cells to the north, south, east, west
                if (board[row - 1][col] == 1) neighbors++;
                if (board[row + 1][col] == 1) neighbors++;
                if (board[row][col - 1] == 1) neighbors++;
                if (board[row][col + 1] == 1) neighbors++;

                // Apply the game of life rules
                if (board[row][col] == 0 && neighbors == 3) board[row][col] = 1;
                if (board[row][col] == 1 && (neighbors < 2 || neighbors > 3)) board[row][col] = 0;
            }
        }

        // Print the game board
        for (int row = 0; row < 10; row++)
        {
            for (int col = 0; col < 10; col++)
            {
                printf("%d ", board[row][col]);
            }
            printf("\n");
        }
    }

    return 0;
}