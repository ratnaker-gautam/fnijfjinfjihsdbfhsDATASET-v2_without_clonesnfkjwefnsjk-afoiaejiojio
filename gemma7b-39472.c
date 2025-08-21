//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int n, m, i, j, x, y, a[MAX][MAX], visited[MAX][MAX], route[MAX][MAX];

    printf("Enter the number of rows and columns: ");
    scanf("%d %d", &n, &m);

    printf("Enter the maze map: ");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            scanf("%d ", &a[i][j]);
        }
    }

    printf("Enter the starting position: ");
    scanf("%d %d", &x, &y);

    printf("Enter the target position: ");
    scanf("%d %d", &x, &y);

    // Calculate the route
    findRoute(a, visited, route, x, y, x, y);

    // Print the route
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", route[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void findRoute(int **a, int **visited, int **route, int x, int y, int targetX, int targetY)
{
    visited[x][y] = 1;

    if (x == targetX && y == targetY)
    {
        return;
    }

    // Move right
    if (a[x][y] == 1 && visited[x+1][y] == 0)
    {
        route[x][y] = 1;
        findRoute(a, visited, route, x+1, y, targetX, targetY);
    }

    // Move left
    if (a[x][y] == 1 && visited[x-1][y] == 0)
    {
        route[x][y] = 1;
        findRoute(a, visited, route, x-1, y, targetX, targetY);
    }

    // Move up
    if (a[x][y] == 1 && visited[x][y+1] == 0)
    {
        route[x][y] = 1;
        findRoute(a, visited, route, x, y+1, targetX, targetY);
    }

    // Move down
    if (a[x][y] == 1 && visited[x][y-1] == 0)
    {
        route[x][y] = 1;
        findRoute(a, visited, route, x, y-1, targetX, targetY);
    }
}