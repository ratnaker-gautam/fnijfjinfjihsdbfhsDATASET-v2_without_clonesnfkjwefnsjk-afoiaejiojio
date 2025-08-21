//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>

#define WIDTH 20
#define HEIGHT 20

#define MAX_WATER 10

int main()
{
    int **water = NULL;
    int x, y;

    water = (int **)malloc(WIDTH * sizeof(int *) + HEIGHT * sizeof(int));
    for (x = 0; x < WIDTH; x++)
    {
        water[x] = (int *)malloc(HEIGHT * sizeof(int));
    }

    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            water[x][y] = 0;
        }
    }

    water[10][10] = MAX_WATER;

    percolation(water);

    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            printf("%d ", water[x][y]);
        }
        printf("\n");
    }

    free(water);

    return 0;
}

void percolation(int **water)
{
    int x, y;

    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            if (water[x][y] > 0)
            {
                water[x][y] = 1;
                if (x > 0 && water[x - 1][y] == 0)
                {
                    water[x - 1][y] = 1;
                }
                if (x < WIDTH - 1 && water[x + 1][y] == 0)
                {
                    water[x + 1][y] = 1;
                }
                if (y > 0 && water[x][y - 1] == 0)
                {
                    water[x][y - 1] = 1;
                }
                if (y < HEIGHT - 1 && water[x][y + 1] == 0)
                {
                    water[x][y + 1] = 1;
                }
            }
        }
    }
}