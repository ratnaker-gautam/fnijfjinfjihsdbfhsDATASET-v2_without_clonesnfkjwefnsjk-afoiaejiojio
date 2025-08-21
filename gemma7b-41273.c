//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

int main()
{
    int x, y, n, i, j, k, l, maze[MAX][MAX], route[MAX][MAX], visited[MAX][MAX];
    char direction[4] = {'U', 'D', 'R', 'L'};

    // Create a maze
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            maze[i][j] = 0;
            route[i][j] = -1;
            visited[i][j] = 0;
        }
    }

    // Design the maze
    maze[2][2] = 1;
    maze[2][3] = 1;
    maze[3][2] = 1;
    maze[3][3] = 1;

    // Find the route
    n = findRoute(maze, route, visited);

    // Print the route
    for (i = 0; i < n; i++)
    {
        printf("%c ", direction[route[i][0]]), printf("%c ", direction[route[i][1]]), printf("\n");
    }

    return 0;
}

int findRoute(int **maze, int **route, int **visited)
{
    int x, y, n, i, j, k, l, dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};

    n = 0;
    visited[2][2] = 1;
    route[2][2] = 0;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (visited[i][j] == 0 && maze[i][j] == 0)
            {
                for (k = 0; k < 4; k++)
                {
                    x = i + dx[k];
                    y = j + dy[k];

                    if (x >= 0 && x < MAX && y >= 0 && y < MAX && visited[x][y] == 0 && maze[x][y] == 0)
                    {
                        visited[x][y] = 1;
                        route[x][y] = n;
                        n++;
                    }
                }
            }
        }
    }

    return n;
}