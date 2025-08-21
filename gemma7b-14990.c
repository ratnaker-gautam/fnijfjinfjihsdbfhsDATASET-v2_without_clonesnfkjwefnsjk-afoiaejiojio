//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main()
{
    int i, j, n, m, t, x, y;
    char grid[MAX_SIZE][MAX_SIZE];
    time_t start, end;

    // Initialize the grid
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            grid[i][j] = '-';
        }
    }

    // Create a storm
    grid[20][20] = 'H';
    grid[20][21] = 'H';
    grid[21][20] = 'H';
    grid[21][21] = 'H';

    // Simulate the weather
    start = time(NULL);
    for (t = 0; t < 100; t++)
    {
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                if (grid[i][j] == 'H')
                {
                    x = rand() % 4 - 2;
                    y = rand() % 4 - 2;
                    grid[i + x][j + y] = 'H';
                }
            }
        }
    }

    end = time(NULL);
    printf("Time taken: %ld seconds\n", end - start);

    // Print the grid
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}