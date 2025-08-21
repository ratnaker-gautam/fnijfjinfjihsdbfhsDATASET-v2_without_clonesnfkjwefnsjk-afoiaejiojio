//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20  // Size of the grid
#define P 0.5 // Probability of a site being open

// Function to initialize the grid
void initGrid(int grid[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            grid[i][j] = (rand() < P * RAND_MAX) ? 1 : 0;
        }
    }
}

// Function to print the grid
void printGrid(int grid[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a site is open
int isOpen(int grid[N][N], int x, int y)
{
    return grid[x][y] == 1;
}

// Function to check if a site is percolating
int isPercolating(int grid[N][N])
{
    // Check if the top row is connected to the bottom row
    for (int i = 0; i < N; i++)
    {
        if (isOpen(grid, i, 0))
        {
            // Recursively check if the site is connected to the bottom row
            if (dfs(grid, i, 0))
            {
                return 1;
            }
        }
    }

    return 0;
}

// Depth-first search function to check if a site is connected to the bottom row
int dfs(int grid[N][N], int x, int y)
{
    // Check if the site is out of bounds or closed
    if (x < 0 || x >= N || y < 0 || y >= N || !isOpen(grid, x, y))
    {
        return 0;
    }

    // Mark the site as visited
    grid[x][y] = 2;

    // Recursively check the adjacent sites
    return dfs(grid, x - 1, y) || dfs(grid, x + 1, y) || dfs(grid, x, y - 1) || dfs(grid, x, y + 1);
}

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    int grid[N][N];
    initGrid(grid);

    // Print the grid
    printf("Initial grid:\n");
    printGrid(grid);

    // Check if the grid is percolating
    int percolating = isPercolating(grid);

    // Print the result
    printf("Is the grid percolating? %s\n", percolating ? "Yes" : "No");

    return 0;
}