//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int n, m, i, j, x, y;
    int **maze = NULL;
    int **visited = NULL;

    printf("Enter the number of rows: ");
    scanf("%d", &n);

    printf("Enter the number of columns: ");
    scanf("%d", &m);

    maze = (int **)malloc(n * sizeof(int *));
    visited = (int **)malloc(n * sizeof(int *));

    for (i = 0; i < n; i++)
    {
        maze[i] = (int *)malloc(m * sizeof(int));
        visited[i] = (int *)malloc(m * sizeof(int));
    }

    printf("Enter the maze: ");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            scanf("%d ", &maze[i][j]);
        }
    }

    printf("Enter the starting position (x, y): ");
    scanf("%d %d", &x, &y);

    printf("Enter the target position (x, y): ");
    scanf("%d %d", &x, &y);

    findRoute(maze, visited, x, y, x, y);

    return 0;
}

void findRoute(int **maze, int **visited, int x, int y, int targetX, int targetY)
{
    if (visited[x][y] == 1)
    {
        return;
    }

    visited[x][y] = 1;

    if (x == targetX && y == targetY)
    {
        printf("Path found!\n");
        return;
    }

    // Move up
    if (maze[x][y - 1] == 0 && visited[x][y - 1] == 0)
    {
        findRoute(maze, visited, x, y - 1, targetX, targetY);
    }

    // Move down
    if (maze[x][y + 1] == 0 && visited[x][y + 1] == 0)
    {
        findRoute(maze, visited, x, y + 1, targetX, targetY);
    }

    // Move right
    if (maze[x + 1][y] == 0 && visited[x + 1][y] == 0)
    {
        findRoute(maze, visited, x + 1, y, targetX, targetY);
    }

    // Move left
    if (maze[x - 1][y] == 0 && visited[x - 1][y] == 0)
    {
        findRoute(maze, visited, x - 1, y, targetX, targetY);
    }
}