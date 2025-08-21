//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: active
#include <stdio.h>

// Greedy Algorithm to find the shortest path from one cell to another in a grid
int shortestPath(int gridSize, int initialX, int initialY, int finalX, int finalY)
{
    // Create a new grid with the same size as the input grid and initialize all cells to a high value
    int grid[gridSize][gridSize];
    for (int i = 0; i < gridSize; i++)
    {
        for (int j = 0; j < gridSize; j++)
        {
            grid[i][j] = 1000000;
        }
    }

    // Start a loop that iterates over each cell in the grid
    for (int i = 0; i < gridSize; i++)
    {
        for (int j = 0; j < gridSize; j++)
        {
            // Check if it is the initial or final cell
            if (i == initialX && j == initialY)
            {
                grid[i][j] = 0;
            }
            else if (i == finalX && j == finalY)
            {
                grid[i][j] = 0;
            }
            else
            {
                // Create two variables to store the coordinates of the current cell
                int x = i;
                int y = j;

                // Check if it is possible to move to the cell below it
                if (x > 0 && y == gridSize - 1)
                {
                    grid[x - 1][y] = 1 + grid[x][y];
                    x = x - 1;
                    y = gridSize - 1;
                }
                // Check if it is possible to move to the cell to the right
                else if (x == gridSize - 1 && y > 0)
                {
                    grid[x][y - 1] = 1 + grid[x][y];
                    x = gridSize - 1;
                    y = y - 1;
                }
                // Check if it is possible to move to the cell above it
                else if (x > 0 && y > 0)
                {
                    grid[x - 1][y - 1] = 1 + grid[x][y];
                    x = x - 1;
                    y = y - 1;
                }
                // If it is not possible to move to the cell below, to the right, or above, set the value of the current cell to a very high value
                else
                {
                    grid[x][y] = 1000000;
                }
            }
        }
    }

    // Return the value of the cell at the final coordinates
    return grid[finalX][finalY];
}

int main()
{
    int gridSize = 10;
    int initialX = 0;
    int initialY = 0;
    int finalX = 9;
    int finalY = 9;

    printf("The shortest path from (%d, %d) to (%d, %d) is %d steps\n", initialX, initialY, finalX, finalY, shortestPath(gridSize, initialX, initialY, finalX, finalY));

    return 0;
}