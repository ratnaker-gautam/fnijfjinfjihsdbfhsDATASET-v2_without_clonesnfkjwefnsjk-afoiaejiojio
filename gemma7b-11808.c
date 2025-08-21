//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main()
{
    int x, y, i, j, maze[MAX][MAX], path[MAX][MAX], visited[MAX][MAX];
    srand(time(NULL));

    // Maze generation
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            maze[i][j] = rand() % 2;
        }
    }

    // Path finding
    x = 0;
    y = 0;
    path[x][y] = 1;
    visited[x][y] = 1;

    while (!visited[MAX - 1][MAX - 1])
    {
        int dx = rand() % 4 - 1;
        int dy = rand() % 4 - 1;

        if (dx == -1 && maze[x - 1][y] == 0 && visited[x - 1][y] == 0)
        {
            x--;
            path[x][y] = 1;
            visited[x][y] = 1;
        }
        else if (dy == -1 && maze[x][y - 1] == 0 && visited[x][y - 1] == 0)
        {
            y--;
            path[x][y] = 1;
            visited[x][y] = 1;
        }
        else if (dx == 1 && maze[x + 1][y] == 0 && visited[x + 1][y] == 0)
        {
            x++;
            path[x][y] = 1;
            visited[x][y] = 1;
        }
        else if (dy == 1 && maze[x][y + 1] == 0 && visited[x][y + 1] == 0)
        {
            y++;
            path[x][y] = 1;
            visited[x][y] = 1;
        }
    }

    // Print the path
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (path[i][j] == 1)
            {
                printf("%c ", '*');
            }
            else
            {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }

    return 0;
}