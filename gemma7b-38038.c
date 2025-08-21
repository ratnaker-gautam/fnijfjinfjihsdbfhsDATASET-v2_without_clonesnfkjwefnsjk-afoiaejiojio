//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Time to crack the case...

    // Set up the crime scene...
    int size = 10;
    int grid[size][size];
    for (int r = 0; r < size; r++)
    {
        for (int c = 0; c < size; c++)
        {
            grid[r][c] = 0;
        }
    }

    // Place the evidence...
    grid[2][2] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    // Simulate the rain...
    int iterations = 0;
    while (grid[1][1] == 0 && iterations < 100)
    {
        // Randomly select a wet tile...
        int r = rand() % size;
        int c = rand() % size;

        // If the tile is not already wet...
        if (grid[r][c] == 0)
        {
            // Make it wet...
            grid[r][c] = 1;

            // Spread the wetness...
            if (r > 0) grid[r - 1][c] = 1;
            if (c > 0) grid[r][c - 1] = 1;
            if (r < size - 1) grid[r + 1][c] = 1;
            if (c < size - 1) grid[r][c + 1] = 1;
        }

        iterations++;
    }

    // The case is cracked...
    printf("The culprit is... the water!");

    return 0;
}