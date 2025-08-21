//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 20
#define NUM_SIMS 1000

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE];
    int i, j, sim, x, y;
    int num_wet = 0;
    int wet_cells[NUM_SIMS];

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Simulate NUM_SIMS times
    for (sim = 0; sim < NUM_SIMS; sim++)
    {
        // Randomly choose two cells
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;

        // If both cells are dry and not the same, make them wet
        if (board[x][y] == 0 && board[x][y] != board[x][y])
        {
            board[x][y] = 1;
            num_wet++;
        }
    }

    // Store the number of wet cells for each simulation
    for (sim = 0; sim < NUM_SIMS; sim++)
    {
        wet_cells[sim] = num_wet;
    }

    // Print the results
    printf("Number of wet cells for each simulation:\n");
    for (sim = 0; sim < NUM_SIMS; sim++)
    {
        printf("%d\n", wet_cells[sim]);
    }

    return 0;
}