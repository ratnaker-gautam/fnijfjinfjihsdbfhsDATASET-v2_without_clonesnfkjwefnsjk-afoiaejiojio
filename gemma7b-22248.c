//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int x, y, n, i, j, maze[MAX][MAX], visited[MAX][MAX], route[MAX][MAX];

    // Create the maze
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            maze[i][j] = 0;
            visited[i][j] = 0;
            route[i][j] = 0;
        }
    }

    // Draw the maze
    maze[5][5] = 1;
    maze[5][6] = 1;
    maze[6][5] = 1;
    maze[6][6] = 1;
    maze[6][7] = 1;
    maze[7][6] = 1;
    maze[7][7] = 1;
    maze[8][7] = 1;

    // Find the route
    findRoute(maze, visited, route, 0, 0);

    // Print the route
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", route[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void findRoute(int **maze, int **visited, int **route, int x, int y)
{
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    if (x < 0 || x >= MAX || y < 0 || y >= MAX)
    {
        return;
    }

    if (visited[x][y] || maze[x][y] != 1)
    {
        return;
    }

    visited[x][y] = 1;

    for (int i = 0; i < 4; i++)
    {
        findRoute(maze, visited, route, x + dx[i], y + dy[i]);
    }

    route[x][y] = 1;
}