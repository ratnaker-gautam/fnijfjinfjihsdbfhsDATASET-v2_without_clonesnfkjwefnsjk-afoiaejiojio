//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int x, y, i, j, maze[MAX][MAX], visited[MAX][MAX], path[MAX][MAX];

    // Create a 2D maze
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            maze[i][j] = 0;
            visited[i][j] = 0;
            path[i][j] = 0;
        }
    }

    // Define the maze layout
    maze[0][0] = 1;
    maze[0][2] = 1;
    maze[1][0] = 1;
    maze[1][2] = 1;
    maze[2][0] = 1;
    maze[2][1] = 1;
    maze[2][2] = 1;

    // Find the path
    findPath(maze, visited, path, 0, 0);

    // Print the path
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", path[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void findPath(int **maze, int **visited, int **path, int x, int y)
{
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    if (x < 0 || x >= MAX || y < 0 || y >= MAX || visited[x][y] || maze[x][y] == 0)
    {
        return;
    }

    visited[x][y] = 1;

    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (maze[nx][ny] && !visited[nx][ny])
        {
            path[nx][ny] = path[x][y] + 1;
            findPath(maze, visited, path, nx, ny);
        }
    }
}