//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

int main()
{
    int n, m, i, j, x, y;
    char **maze = NULL;
    int **visited = NULL;

    printf("Enter the number of rows and columns in the maze: ");
    scanf("%d %d", &n, &m);

    maze = (char **)malloc(n * sizeof(char *));
    visited = (int **)malloc(n * sizeof(int *));

    for (i = 0; i < n; i++)
    {
        maze[i] = (char *)malloc(m * sizeof(char));
        visited[i] = (int *)malloc(m * sizeof(int));
    }

    printf("Enter the maze layout (use '#' for walls, '.' for free space): ");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            scanf("%c", &maze[i][j]);
        }
    }

    printf("Enter the starting position of the maze runner (x, y): ");
    scanf("%d %d", &x, &y);

    printf("Enter the target position of the maze runner (x, y): ");
    scanf("%d %d", &x, &y);

    findRoute(maze, visited, x, y, x, y);

    return 0;
}

void findRoute(char **maze, int **visited, int x, int y, int targetX, int targetY)
{
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    visited[x][y] = 1;

    for (int i = 0; i < 4; i++)
    {
        int newX = x + dx[i];
        int newY = y + dy[i];

        if (newX >= 0 && newX < MAX && newY >= 0 && newY < MAX && maze[newX][newY] != '#' && visited[newX][newY] == 0)
        {
            findRoute(maze, visited, newX, newY, targetX, targetY);
        }
    }

    if (x == targetX && y == targetY)
    {
        printf("The route to the target position has been found.\n");
    }
}