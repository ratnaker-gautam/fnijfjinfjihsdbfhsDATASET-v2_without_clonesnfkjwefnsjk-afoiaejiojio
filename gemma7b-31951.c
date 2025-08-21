//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int x, y, i, j, maze[MAX][MAX], visited[MAX][MAX], route[MAX][MAX], distance[MAX][MAX];

    // Create a 2D maze
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            maze[i][j] = 0;
            visited[i][j] = 0;
            route[i][j] = -1;
            distance[i][j] = MAX;
        }
    }

    // Design the maze
    maze[2][2] = 1;
    maze[2][3] = 1;
    maze[3][2] = 1;
    maze[3][3] = 1;
    maze[4][2] = 1;
    maze[4][3] = 1;

    // Find the shortest route
    findRoute(maze, visited, route, distance, 0, 0);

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

void findRoute(int **maze, int **visited, int **route, int **distance, int x, int y)
{
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    if (x < 0 || x >= MAX || y < 0 || y >= MAX || visited[x][y] || maze[x][y] != 0)
    {
        return;
    }

    visited[x][y] = 1;

    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (distance[nx][ny] > distance[x][y] + 1)
        {
            distance[nx][ny] = distance[x][y] + 1;
            route[nx][ny] = x;
            findRoute(maze, visited, route, distance, nx, ny);
        }
    }
}