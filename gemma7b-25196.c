//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("cls");
    printf("Love's Journey: A Game of Life\n\n");

    // Define the grid
    int grid[5][5] = {{0, 0, 0, 0, 0},
                              {0, 1, 1, 0, 0},
                              {0, 1, 0, 1, 0},
                              {0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 0}};

    // Display the grid
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for (int t = 0; t < 10; t++)
    {
        // Calculate the next generation
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                int neighbors = 0;
                if (grid[r - 1][c] == 1) neighbors++;
                if (grid[r + 1][c] == 1) neighbors++;
                if (grid[r][c - 1] == 1) neighbors++;
                if (grid[r][c + 1] == 1) neighbors++;

                if (grid[r][c] == 1 && neighbors < 2) grid[r][c] = 0;
                if (grid[r][c] == 0 && neighbors == 3) grid[r][c] = 1;
            }
        }

        // Display the next generation
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                printf("%d ", grid[r][c]);
            }
            printf("\n");
        }
    }

    // End of the game
    printf("The journey ends.\n");

    return 0;
}