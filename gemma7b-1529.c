//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void main()
{
    int **maze = NULL;
    int **visited = NULL;
    int x, y, i, j, r, c, direction = 0, found = 0;

    maze = (int **)malloc(MAX * sizeof(int *));
    visited = (int **)malloc(MAX * sizeof(int *));

    for (x = 0; x < MAX; x++)
    {
        maze[x] = (int *)malloc(MAX * sizeof(int));
        visited[x] = (int *)malloc(MAX * sizeof(int));
    }

    srand(time(NULL));

    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            maze[x][y] = rand() % 2;
            visited[x][y] = 0;
        }
    }

    x = y = 0;

    visited[x][y] = 1;

    while (!found)
    {
        switch (direction)
        {
            case 0:
                y++;
                break;
            case 1:
                x++;
                break;
            case 2:
                y--;
                break;
            case 3:
                x--;
                break;
        }

        if (maze[x][y] == 0 && visited[x][y] == 0)
        {
            visited[x][y] = 1;
            if (x == MAX - 1 && y == MAX - 1)
            {
                found = 1;
            }
        }
        else
        {
            direction = (direction + 1) % 4;
        }
    }

    printf("The path is found!");

    free(maze);
    free(visited);

    return 0;
}