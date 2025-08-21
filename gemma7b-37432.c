//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int x, y;
    int maze[MAX][MAX] = {{0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
                              {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
                              {0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    printf("Enter the starting position (x, y): ");
    scanf("%d %d", &x, &y);

    findRoute(x, y, maze);

    return 0;
}

void findRoute(int x, int y, int **maze)
{
    int dx[] = {1, 0, -1, 0};
    int dy[] = {0, 1, 0, -1};

    int i, j;
    for (i = 0; i < 4; i++)
    {
        int newX = x + dx[i];
        int newY = y + dy[i];

        if (newX < 0 || newX >= MAX || newY < 0 || newY >= MAX)
            continue;

        if (maze[newX][newY] == 1)
        {
            findRoute(newX, newY, maze);
            return;
        }
    }

    printf("No route found.\n");
}