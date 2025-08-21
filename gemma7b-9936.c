//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i, j, x, y;
    int grid[10][10] = {0};
    int temp[10][10] = {0};
    int n = 10;

    // Initialize grid and temp with random numbers
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            grid[i][j] = rand() % 10;
            temp[i][j] = grid[i][j];
        }
    }

    // Simulate weather pattern
    for(x = 0; x < 10; x++)
    {
        for(y = 0; y < 10; y++)
        {
            if(x == 0 || y == 0)
            {
                temp[x][y] = grid[x][y] + 2;
            }
            else if(x == n - 1 || y == n - 1)
            {
                temp[x][y] = grid[x][y] - 2;
            }
            else
            {
                temp[x][y] = grid[x][y] + 1;
            }
        }
    }

    // Print the weather pattern
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            printf("%d ", temp[i][j]);
        }
        printf("\n");
    }

    return 0;
}