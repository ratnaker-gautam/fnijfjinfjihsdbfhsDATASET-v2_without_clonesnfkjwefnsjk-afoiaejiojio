//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x, y, a[10][10], vis[10][10], i, j, k, l, path[10][10];

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            a[i][j] = 0;
            vis[i][j] = 0;
            path[i][j] = 0;
        }
    }

    a[0][0] = 1;
    a[0][1] = 1;
    a[1][0] = 1;
    a[1][1] = 1;

    x = 0;
    y = 0;

    vis[x][y] = 1;

    k = 0;
    l = 0;

    while (!vis[x][y])
    {
        k = (x - 1) * 10 + y;
        l = (x + 1) * 10 + y;

        if (a[k][0] && !vis[k][0])
        {
            path[x][y] = k;
            x = k / 10;
            y = k % 10;
            vis[x][y] = 1;
        }
        else if (a[l][0] && !vis[l][0])
        {
            path[x][y] = l;
            x = l / 10;
            y = l % 10;
            vis[x][y] = 1;
        }
        else
        {
            break;
        }
    }

    printf("Path:");

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%d ", path[i][j]);
        }
    }

    printf("\n");

    return 0;
}