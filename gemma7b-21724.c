//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Create a 10x10 grid of cells
    int **grid = malloc(10 * sizeof(int *));
    for (int i = 0; i < 10; i++)
    {
        grid[i] = malloc(10 * sizeof(int));
        for (int j = 0; j < 10; j++)
        {
            grid[i][j] = 0;
        }
    }

    // Generate a random seed for the maze
    srand(time(NULL));

    // Dig a tunnel in the maze
    int x = rand() % 10;
    int y = rand() % 10;
    grid[x][y] = 1;

    // Recursively dig the tunnel
    dig(grid, x, y);

    // Print the maze
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Free the memory
    for (int i = 0; i < 10; i++)
    {
        free(grid[i]);
    }
    free(grid);

    return 0;
}

void dig(int **grid, int x, int y)
{
    // If the cell is not a wall and has not been visited
    if (grid[x][y] == 0 && grid[x][y] != 2)
    {
        // Mark the cell as visited
        grid[x][y] = 2;

        // Dig to the north
        dig(grid, x, y - 1);

        // Dig to the south
        dig(grid, x, y + 1);

        // Dig to the east
        dig(grid, x + 1, y);

        // Dig to the west
        dig(grid, x - 1, y);
    }
}