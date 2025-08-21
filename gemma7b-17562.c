//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1024

int main()
{
    int **grid = NULL;
    int size = MAX_SIZE;
    int seed = time(NULL);

    // Allocate memory for the grid
    grid = malloc(size * size * sizeof(int));
    if (grid == NULL)
    {
        return 1;
    }

    // Initialize the grid
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            grid[i][j] = 0;
        }
    }

    // Percolation
    int x, y, r, n, p;
    printf("Enter number of iterations: ");
    scanf("%d", &n);

    for (int iter = 0; iter < n; iter++)
    {
        printf("Enter the number of drops: ");
        scanf("%d", &p);

        for (int i = 0; i < p; i++)
        {
            printf("Enter the x and y coordinates of the drop: ");
            scanf("%d %d", &x, &y);

            // Randomly assign a radius
            r = rand() % MAX_SIZE;

            // Flood fill the cell
            floodFill(grid, size, x, y, r);
        }
    }

    // Display the grid
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Free memory
    free(grid);

    return 0;
}

void floodFill(int **grid, int size, int x, int y, int r)
{
    // Check if the cell is within the bounds of the grid
    if (x < 0 || x >= size || y < 0 || y >= size)
    {
        return;
    }

    // If the cell has already been visited or is not a water cell, return
    if (grid[x][y] != 0)
    {
        return;
    }

    // Mark the cell as visited
    grid[x][y] = 1;

    // Flood fill the neighboring cells
    floodFill(grid, size, x - 1, y, r);
    floodFill(grid, size, x + 1, y, r);
    floodFill(grid, size, x, y - 1, r);
    floodFill(grid, size, x, y + 1, r);
}