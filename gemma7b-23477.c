//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int i, j, x, y, maze[MAX][MAX], route[MAX][MAX], visited[MAX][MAX];

    // Create a 2D maze
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            maze[i][j] = 0;
            route[i][j] = -1;
            visited[i][j] = 0;
        }
    }

    // Draw the maze
    maze[5][5] = 1;
    maze[5][6] = 1;
    maze[6][5] = 1;
    maze[6][6] = 1;
    maze[6][7] = 1;
    maze[7][6] = 1;

    // Find the route
    x = 0;
    y = 0;
    route[x][y] = 0;
    visited[x][y] = 1;

    while (route[x][y] != -1)
    {
        // Find the direction of the next move
        int dx = 0, dy = 0;
        if (maze[x + dx][y] == 0 && visited[x + dx][y] == 0)
        {
            dx = 1;
        }
        else if (maze[x][y + dy] == 0 && visited[x][y + dy] == 0)
        {
            dy = 1;
        }
        else if (maze[x - dx][y] == 0 && visited[x - dx][y] == 0)
        {
            dx = -1;
        }
        else if (maze[x][y - dy] == 0 && visited[x][y - dy] == 0)
        {
            dy = -1;
        }

        // Make the next move
        x += dx;
        y += dy;
        route[x][y] = route[x - dx][y - dy] + 1;
        visited[x][y] = 1;
    }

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