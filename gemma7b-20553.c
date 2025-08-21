//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_CELLS 100

#define ALIVE 1
#define DEAD 0

int main()
{
    int cells[MAX_CELLS];
    int i, j, k, l, n, alive_cells = 0;

    // Initialize the cells
    for (i = 0; i < MAX_CELLS; i++)
    {
        cells[i] = DEAD;
    }

    // Set some cells to ALIVE
    cells[10] = ALIVE;
    cells[11] = ALIVE;
    cells[12] = ALIVE;
    cells[13] = ALIVE;
    cells[20] = ALIVE;

    // Simulate the Game of Life
    for (n = 0; n < 10; n++)
    {
        for (i = 0; i < MAX_CELLS; i++)
        {
            alive_cells = 0;

            // Count the number of alive neighbors
            for (j = -1; j <= 1; j++)
            {
                for (k = -1; k <= 1; k++)
                {
                    if (cells[i + j] == ALIVE && cells[i + k] == ALIVE)
                    {
                        alive_cells++;
                    }
                }
            }

            // Apply the Game of Life rules
            if (cells[i] == ALIVE && alive_cells < 2)
            {
                cells[i] = DEAD;
            }
            else if (cells[i] == DEAD && alive_cells == 3)
            {
                cells[i] = ALIVE;
            }
        }

        // Print the cells
        for (l = 0; l < MAX_CELLS; l++)
        {
            printf("%d ", cells[l]);
        }

        printf("\n");
    }

    return 0;
}