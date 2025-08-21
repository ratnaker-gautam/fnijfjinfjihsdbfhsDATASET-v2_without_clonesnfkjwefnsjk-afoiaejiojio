//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int x, y, i, j, k, l, maze[MAX][MAX], route[MAX][MAX], visited[MAX][MAX];

    // Create the maze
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
    maze[4][2] = 1;
    maze[4][3] = 1;

    // Find the route
    route_finder(maze, route, visited, x, y);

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

void route_finder(int **maze, int **route, int **visited, int x, int y)
{
    int dx[] = {1, 0, -1, 0};
    int dy[] = {0, 1, 0, -1};

    visited[x][y] = 1;

    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx >= 0 && ny >= 0 && nx < MAX && ny < MAX && maze[nx][ny] == 0 && visited[nx][ny] == 0)
        {
            route[nx][ny] = route[x][y] + 1;
            route_finder(maze, route, visited, nx, ny);
        }
    }
}