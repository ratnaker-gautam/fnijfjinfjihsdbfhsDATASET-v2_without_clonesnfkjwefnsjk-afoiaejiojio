//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>

int main()
{
    // Create a 2D array to store the game of life cells
    int cells[10][10] = {{0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
                              {1, 1, 0, 1, 0, 0, 1, 1, 0, 0},
                              {1, 0, 1, 0, 1, 1, 0, 0, 1, 0},
                              {0, 1, 0, 1, 0, 0, 1, 1, 0, 0},
                              {0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
                              {1, 0, 0, 1, 0, 1, 0, 0, 0, 0},
                              {1, 1, 1, 0, 0, 0, 1, 1, 0, 0},
                              {0, 0, 1, 0, 1, 0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 1, 0, 0, 1, 0, 0, 0, 0}};

    // Print the initial state of the game of life
    for (int r = 0; r < 10; r++)
    {
        for (int c = 0; c < 10; c++)
        {
            printf("%d ", cells[r][c]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for (int t = 0; t < 10; t++)
    {
        // Calculate the number of neighbors for each cell
        for (int r = 0; r < 10; r++)
        {
            for (int c = 0; c < 10; c++)
            {
                int neighbors = 0;
                if (cells[r - 1][c] == 1) neighbors++;
                if (cells[r + 1][c] == 1) neighbors++;
                if (cells[r][c - 1] == 1) neighbors++;
                if (cells[r][c + 1] == 1) neighbors++;
                cells[r][c] = (neighbors == 2) || (neighbors == 3);
            }
        }
    }

    // Print the final state of the game of life
    for (int r = 0; r < 10; r++)
    {
        for (int c = 0; c < 10; c++)
        {
            printf("%d ", cells[r][c]);
        }
        printf("\n");
    }

    return 0;
}