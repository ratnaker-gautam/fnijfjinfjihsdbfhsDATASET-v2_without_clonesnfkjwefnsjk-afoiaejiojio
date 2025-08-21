//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

#define EMPTY 0
#define FILLED 1
#define BORDER 2

int main()
{
    int **map = NULL;
    int x, y;
    int seed = time(NULL);

    map = malloc(HEIGHT * sizeof(int *));
    for (y = 0; y < HEIGHT; y++)
    {
        map[y] = malloc(WIDTH * sizeof(int));
    }

    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            map[y][x] = EMPTY;
        }
    }

    map[20][20] = FILLED;
    map[20][21] = FILLED;
    map[21][20] = FILLED;
    map[21][21] = FILLED;

    percolation(map, WIDTH, HEIGHT);

    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            printf("%d ", map[y][x]);
        }
        printf("\n");
    }

    free(map);

    return 0;
}

void percolation(int **map, int width, int height)
{
    int x, y;

    for (x = 0; x < width; x++)
    {
        for (y = 0; y < height; y++)
        {
            if (map[y][x] == FILLED)
            {
                map[y][x] = BORDER;
                if (x > 0 && map[y][x - 1] == EMPTY)
                {
                    map[y][x - 1] = FILLED;
                }
                if (x < width - 1 && map[y][x + 1] == EMPTY)
                {
                    map[y][x + 1] = FILLED;
                }
                if (y > 0 && map[y - 1][x] == EMPTY)
                {
                    map[y - 1][x] = FILLED;
                }
                if (y < height - 1 && map[y + 1][x] == EMPTY)
                {
                    map[y + 1][x] = FILLED;
                }
            }
        }
    }
}