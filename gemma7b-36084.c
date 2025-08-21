//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int maze[MAX][MAX] = {{0, 1, 1, 0, 0, 0, 1, 0, 0, 0},
                              {0, 1, 0, 1, 1, 0, 0, 1, 0, 0},
                              {1, 1, 1, 0, 0, 0, 1, 0, 1, 0},
                              {0, 0, 1, 0, 1, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 1, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                              {1, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int x, y;
    printf("Enter the starting point (x, y): ");
    scanf("%d %d", &x, &y);

    int destination_x, destination_y;
    printf("Enter the destination point (x, y): ");
    scanf("%d %d", &destination_x, &destination_y);

    int path[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    find_path(maze, x, y, destination_x, destination_y, path);

    if (path[destination_x][destination_y] == 1)
    {
        printf("Path found!\n");
        draw_path(maze, path);
    }
    else
    {
        printf("No path found.\n");
    }

    return 0;
}

void find_path(int **maze, int x, int y, int destination_x, int destination_y, int **path)
{
    if (maze[x][y] == 1 && path[x][y] == 0)
    {
        path[x][y] = 1;

        if (x == destination_x && y == destination_y)
        {
            return;
        }

        find_path(maze, x - 1, y, destination_x, destination_y, path);
        find_path(maze, x + 1, y, destination_x, destination_y, path);
        find_path(maze, x, y - 1, destination_x, destination_y, path);
        find_path(maze, x, y + 1, destination_x, destination_y, path);
    }
}

void draw_path(int **maze, int **path)
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (path[i][j] == 1)
            {
                maze[i][j] = 2;
            }
        }
    }

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", maze[i][j]);
        }

        printf("\n");
    }
}