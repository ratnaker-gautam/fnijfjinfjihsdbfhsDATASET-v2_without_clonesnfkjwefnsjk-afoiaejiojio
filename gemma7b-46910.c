//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_CELLS 20

int main()
{
    int cells[MAX_CELLS];
    int i, j, k, l, generation = 0, alive_cells = 0;

    // Initialize the game board
    for (i = 0; i < MAX_CELLS; i++)
    {
        cells[i] = 0;
    }

    // Seed the random number generator
    srand(time(NULL));

    // Create a random number of alive cells
    alive_cells = rand() % MAX_CELLS;

    // Place the alive cells on the board
    for (i = 0; i < alive_cells; i++)
    {
        cells[rand() % MAX_CELLS] = 1;
    }

    // Game loop
    while (1)
    {
        // Calculate the next generation
        for (k = 0; k < MAX_CELLS; k++)
        {
            int num_alive_neighbors = 0;

            // Check the number of alive neighbors for each cell
            for (l = -1; l <= 1; l++)
            {
                if (cells[k + l] == 1)
                {
                    num_alive_neighbors++;
                }
            }

            // Update the cell's state based on its number of alive neighbors
            if (cells[k] == 1 && num_alive_neighbors < 2)
            {
                cells[k] = 0;
            }
            else if (cells[k] == 0 && num_alive_neighbors == 3)
            {
                cells[k] = 1;
            }
        }

        // Increment the generation number
        generation++;

        // Print the game board
        for (i = 0; i < MAX_CELLS; i++)
        {
            printf("%d ", cells[i]);
        }

        printf("\n");

        // Check if the game is over
        if (alive_cells == 0)
        {
            printf("Game over! Generation: %d", generation);
            break;
        }

        // Pause the game
        system("pause");
    }

    return 0;
}