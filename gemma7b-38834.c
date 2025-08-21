//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 100

int main()
{
    int i, j, k, l, cell_status[MAX_CELLS], generation = 0;

    // Initialize cell status
    for (i = 0; i < MAX_CELLS; i++)
    {
        cell_status[i] = 0;
    }

    // Randomly activate some cells
    srand(time(NULL));
    for (i = 0; i < MAX_CELLS; i++)
    {
        if (rand() % 2 == 0)
        {
            cell_status[i] = 1;
        }
    }

    // Simulate generations
    while (generation < 10)
    {
        generation++;

        // Calculate the next generation
        for (i = 0; i < MAX_CELLS; i++)
        {
            int num_neighbors = 0;
            for (j = -1; j <= 1; j++)
            {
                for (k = -1; k <= 1; k++)
                {
                    if (i + j >= 0 && i + j < MAX_CELLS && cell_status[i + j] == 1)
                    {
                        num_neighbors++;
                    }
                }
            }

            if (cell_status[i] == 1 && num_neighbors < 2)
            {
                cell_status[i] = 0;
            }
            else if (cell_status[i] == 0 && num_neighbors == 3)
            {
                cell_status[i] = 1;
            }
        }

        // Print the cell status
        for (l = 0; l < MAX_CELLS; l++)
        {
            printf("%d ", cell_status[l]);
        }

        printf("\n");
    }

    return 0;
}