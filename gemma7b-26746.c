//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 20
#define MAX_GENERATIONS 10

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    int board[MAX_CELLS][MAX_CELLS] = {{0}};

    // Initialize the game board with random cells
    for (int i = 0; i < MAX_CELLS; i++)
    {
        for (int j = 0; j < MAX_CELLS; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate the game of life for multiple generations
    for (int generation = 0; generation < MAX_GENERATIONS; generation++)
    {
        // Calculate the number of neighbors for each cell
        for (int i = 0; i < MAX_CELLS; i++)
        {
            for (int j = 0; j < MAX_CELLS; j++)
            {
                int neighbors = 0;
                if (i > 0) neighbors++;
                if (i < MAX_CELLS - 1) neighbors++;
                if (j > 0) neighbors++;
                if (j < MAX_CELLS - 1) neighbors++;

                // Apply the game of life rules
                if (board[i][j] == 1 && neighbors < 2) board[i][j] = 0;
                if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
            }
        }

        // Print the game board
        for (int i = 0; i < MAX_CELLS; i++)
        {
            for (int j = 0; j < MAX_CELLS; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}