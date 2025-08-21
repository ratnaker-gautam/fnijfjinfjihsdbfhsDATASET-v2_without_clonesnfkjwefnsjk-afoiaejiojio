//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int n, m, i, j, x, y, path[MAX][MAX], visited[MAX][MAX];
    char maze[MAX][MAX] = {{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {'#', '#', '#', '#', '#', '#', '#', ' ', ' ', ' '},
                              {'#', ' ', '#', '#', '#', ' ', '#', ' ', ' ', ' '},
                              {'#', ' ', ' ', '#', '#', ' ', '#', ' ', ' ', ' '},
                              {'#', ' ', ' ', ' ', '#', ' ', '#', ' ', ' ', ' '},
                              {'#', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', ' '},
                              {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {'#', '#', '#', '#', '#', '#', '#', '#', '#', ' '},
                              {'#', '#', '#', '#', '#', '#', '#', '#', '#', ' '}};

    n = m = 10;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            visited[i][j] = 0;
            path[i][j] = -1;
        }
    }

    x = y = 0;

    path[x][y] = 0;

    visited[x][y] = 1;

    while (path[x][y] != -1)
    {
        int dx[] = {0, 1, 0, -1};
        int dy[] = {1, 0, -1, 0};

        for (i = 0; i < 4; i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && ny >= 0 && nx < n && ny < m && maze[nx][ny] != '#' && visited[nx][ny] == 0)
            {
                path[nx][ny] = path[x][y] + 1;
                visited[nx][ny] = 1;
                x = nx;
                y = ny;
            }
        }
    }

    printf("The shortest path is: \n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", path[i][j]);
        }
        printf("\n");
    }

    return 0;
}