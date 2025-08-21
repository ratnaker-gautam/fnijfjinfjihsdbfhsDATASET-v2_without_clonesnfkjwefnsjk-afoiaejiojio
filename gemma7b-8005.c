//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void display_maze(int **maze, int n)
{
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    int n = 5;
    int **maze = (int **)malloc(n * sizeof(int *));
    for(int i = 0; i < n; i++)
    {
        maze[i] = (int *)malloc(n * sizeof(int));
    }

    maze[2][2] = 1;
    maze[2][3] = 1;
    maze[3][2] = 1;
    maze[3][3] = 1;

    display_maze(maze, n);

    // Find the route using a recursive function
    find_route(maze, n, 0, 0, "");

    display_maze(maze, n);

    return 0;
}

void find_route(int **maze, int n, int x, int y, char *path)
{
    if(x == n - 1 && y == n - 1)
    {
        printf("Path: %s\n", path);
        return;
    }

    // Check if the position is valid and the cell is not blocked
    if(x >= 0 && x < n && y >= 0 && y < n && maze[x][y] == 0)
    {
        // Mark the position as visited
        maze[x][y] = 2;

        // Recursively explore the left and right directions
        find_route(maze, n, x - 1, y, path);
        find_route(maze, n, x + 1, y, path);

        // Recursively explore the up and down directions
        find_route(maze, n, x, y - 1, path);
        find_route(maze, n, x, y + 1, path);

        // Backtrack and reset the position to 0
        maze[x][y] = 0;
    }
}