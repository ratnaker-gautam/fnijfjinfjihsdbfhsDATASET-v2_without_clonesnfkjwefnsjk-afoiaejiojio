//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Initialize the game grid
    int grid[100][100] = {0};

    // Set the initial state of the grid
    grid[0][0] = 1;
    grid[1][1] = 1;
    grid[2][2] = 1;
    grid[3][3] = 1;
    grid[4][4] = 1;
    grid[5][5] = 1;

    // Loop forever
    while (1)
    {
        // Set up the next generation grid
        int nextGrid[100][100] = {0};

        // Check the neighbors of each cell
        for (int i = 0; i < 100; i++)
        {
            for (int j = 0; j < 100; j++)
            {
                // Count the number of neighbors
                int numNeighbors = 0;

                // Check the neighbors in the 8 possible directions
                if (grid[i-1][j-1] == 1) numNeighbors++;
                if (grid[i-1][j] == 1) numNeighbors++;
                if (grid[i-1][j+1] == 1) numNeighbors++;
                if (grid[i][j-1] == 1) numNeighbors++;
                if (grid[i][j+1] == 1) numNeighbors++;
                if (grid[i+1][j-1] == 1) numNeighbors++;
                if (grid[i+1][j] == 1) numNeighbors++;
                if (grid[i+1][j+1] == 1) numNeighbors++;

                // Update the next generation grid based on the rules of the game
                if (grid[i][j] == 1 && (numNeighbors < 2 || numNeighbors > 3)) nextGrid[i][j] = 0;
                else if (grid[i][j] == 0 && numNeighbors == 3) nextGrid[i][j] = 1;
            }
        }

        // Swap the current and next generation grids
        for (int i = 0; i < 100; i++)
        {
            for (int j = 0; j < 100; j++)
            {
                int temp = nextGrid[i][j];
                nextGrid[i][j] = grid[i][j];
                grid[i][j] = temp;
            }
        }
    }

    return 0;
}