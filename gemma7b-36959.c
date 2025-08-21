//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a 10x10 grid of cells
    int grid[10][10] = {{0}};

    // Place a random number of obstacles in the grid
    for (int i = 0; i < 100; i++)
    {
        int x = rand() % 10;
        int y = rand() % 10;
        grid[x][y] = 1;
    }

    // Simulate a particle moving randomly in the grid
    int x = 0;
    int y = 0;
    int direction = rand() % 4;

    // Move the particle for 100 steps
    for (int i = 0; i < 100; i++)
    {
        switch (direction)
        {
            case 0:
                x++;
                break;
            case 1:
                y++;
                break;
            case 2:
                x--;
                break;
            case 3:
                y--;
                break;
        }

        // If the particle has reached an obstacle, change direction
        if (grid[x][y] == 1)
        {
            direction = rand() % 4;
        }
    }

    // Print the final position of the particle
    printf("The final position of the particle is: (%d, %d)\n", x, y);

    return 0;
}