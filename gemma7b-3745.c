//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20

void generate_maze(int **maze, int size)
{
    int i, j, r, c;

    // Allocate memory for the maze
    maze = (int *)malloc(size * size * sizeof(int));

    // Initialize the maze with walls
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < size; j++)
        {
            maze[i][j] = 1;
        }
    }

    // Create the maze
    r = rand() % size;
    c = rand() % size;

    // Set the center cell to open
    maze[r][c] = 0;

    // Recursively dig the maze
    dig_maze(maze, size, r, c);
}

void dig_maze(int **maze, int size, int r, int c)
{
    int i, j;

    // If the cell is not a wall and has not been visited
    if (maze[r][c] == 0 && maze[r][c] != -1)
    {
        // Mark the cell as visited
        maze[r][c] = -1;

        // Dig the north wall
        if (r - 1 >= 0)
        {
            if (maze[r - 1][c] == 1)
            {
                maze[r - 1][c] = 0;
                dig_maze(maze, size, r - 1, c);
            }
        }

        // Dig the south wall
        if (r + 1 < size)
        {
            if (maze[r + 1][c] == 1)
            {
                maze[r + 1][c] = 0;
                dig_maze(maze, size, r + 1, c);
            }
        }

        // Dig the east wall
        if (c + 1 < size)
        {
            if (maze[r][c + 1] == 1)
            {
                maze[r][c + 1] = 0;
                dig_maze(maze, size, r, c + 1);
            }
        }

        // Dig the west wall
        if (c - 1 >= 0)
        {
            if (maze[r][c - 1] == 1)
            {
                maze[r][c - 1] = 0;
                dig_maze(maze, size, r, c - 1);
            }
        }
    }
}

int main()
{
    int size = MAX_SIZE;
    int **maze;

    generate_maze(maze, size);

    // Print the maze
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}