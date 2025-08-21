//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 100

int main()
{
    int cells[MAX_CELLS];
    int i, j, k, r, s, nGenerations = 0;
    srand(time(NULL));

    // Initialize the cells
    for (i = 0; i < MAX_CELLS; i++)
    {
        cells[i] = rand() % 2;
    }

    // Simulate life for a number of generations
    for (nGenerations = 0; nGenerations < 10; nGenerations++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < MAX_CELLS; i++)
        {
            r = (i - 1) % MAX_CELLS;
            s = (i + 1) % MAX_CELLS;
            cells[i] = cells[r] + cells[s] - cells[i] / 2;
        }

        // Update the cells
        for (i = 0; i < MAX_CELLS; i++)
        {
            if (cells[i] < 2)
            {
                cells[i] = 0;
            }
            else if (cells[i] > 3)
            {
                cells[i] = 1;
            }
        }
    }

    // Print the final cells
    for (i = 0; i < MAX_CELLS; i++)
    {
        printf("%d ", cells[i]);
    }

    return 0;
}