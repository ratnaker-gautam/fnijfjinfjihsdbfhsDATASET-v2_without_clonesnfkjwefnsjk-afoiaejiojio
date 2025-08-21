//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

int main()
{
    int x, y, z, i, j, k, l, m, n, maze[MAX][MAX], wall[MAX][MAX];
    time_t t;

    t = time(NULL);

    srand(t);

    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            maze[x][y] = 0;
            wall[x][y] = 0;
        }
    }

    n = rand() % MAX;
    m = rand() % MAX;

    maze[n][m] = 1;

    l = 0;

    while (l < MAX)
    {
        i = rand() % MAX;
        j = rand() % MAX;

        if (maze[i][j] == 0 && wall[i][j] == 0)
        {
            maze[i][j] = 1;
            wall[i][j] = 1;
            l++;
        }
    }

    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            printf("%c ", maze[x][y] ? '#' : '.');
        }
        printf("\n");
    }

    return 0;
}