//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_CELLS 100

int main()
{
    int cells[MAX_CELLS];
    int i, j, k, r, s, t;

    // Initialize the cells
    for (i = 0; i < MAX_CELLS; i++)
    {
        cells[i] = 0;
    }

    // Set some random cells to alive
    for (i = 0; i < MAX_CELLS; i++)
    {
        r = rand() % 2;
        if (r == 0)
        {
            cells[i] = 1;
        }
    }

    // Run the game for 10 generations
    for (t = 0; t < 10; t++)
    {
        // Calculate the next generation
        for (i = 0; i < MAX_CELLS; i++)
        {
            s = 0;
            for (j = -1; j <= 1; j++)
            {
                for (k = -1; k <= 1; k++)
                {
                    if (cells[i + j] && cells[i + k] == 1)
                    {
                        s++;
                    }
                }
            }

            if (cells[i] == 1 && s < 2)
            {
                cells[i] = 0;
            }
            else if (cells[i] == 0 && s == 3)
            {
                cells[i] = 1;
            }
        }

        // Print the cells
        for (i = 0; i < MAX_CELLS; i++)
        {
            printf("%d ", cells[i]);
        }
        printf("\n");
    }

    return 0;
}