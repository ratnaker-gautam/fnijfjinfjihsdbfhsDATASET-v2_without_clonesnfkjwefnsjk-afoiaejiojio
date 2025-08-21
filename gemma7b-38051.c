//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int i, j, x, y, a[MAX][MAX], visited[MAX][MAX], route[MAX][MAX];
    int dx[] = {1, 0, -1, 0};
    int dy[] = {0, 1, 0, -1};

    a[0][0] = 1;
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            visited[i][j] = 0;
            route[i][j] = 0;
        }
    }

    x = 0;
    y = 0;
    visited[x][y] = 1;

    for (i = 0; visited[x][y] == 1; i++)
    {
        for (j = 0; visited[x][y] == 1; j++)
        {
            for (int k = 0; k < 4; k++)
            {
                if (a[x + dx[k]][y + dy[k]] && visited[x + dx[k]][y + dy[k]] == 0)
                {
                    visited[x + dx[k]][y + dy[k]] = 1;
                    route[x][y] = k + 1;
                    x += dx[k];
                    y += dy[k];
                    break;
                }
            }
        }
    }

    printf("The route is:");
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf(" (%d, %d) ", route[i][j], a[i][j]);
        }
    }

    return 0;
}