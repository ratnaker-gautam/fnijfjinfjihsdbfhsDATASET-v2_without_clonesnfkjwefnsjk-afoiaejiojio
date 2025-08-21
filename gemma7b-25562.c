//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdlib.h>
#include <stdio.h>

#define MAX_CELLS 25

int main()
{
    int cells[MAX_CELLS] = {0};
    int i, j, k, l, m, n;
    int generation = 0;

    // Initialize the game board
    for (i = 0; i < MAX_CELLS; i++)
    {
        cells[i] = rand() % 2;
    }

    // Game loop
    while (1)
    {
        // Calculate the next generation
        for (k = 0; k < MAX_CELLS; k++)
        {
            int neighbors = 0;
            for (l = -1; l <= 1; l++)
            {
                for (m = -1; m <= 1; m++)
                {
                    if (cells[k] && cells[k + l] && cells[k + m])
                    {
                        neighbors++;
                    }
                }
            }

            if (cells[k] && neighbors < 2)
            {
                cells[k] = 0;
            }
            else if (cells[k] && neighbors > 3)
            {
                cells[k] = 0;
            }
            else
            {
                cells[k] = 1;
            }
        }

        // Print the game board
        for (n = 0; n < MAX_CELLS; n++)
        {
            printf("%d ", cells[n]);
        }

        printf("\n");

        // Increment the generation
        generation++;

        // Check if the game is over
        if (generation >= 10)
        {
            break;
        }
    }

    return 0;
}