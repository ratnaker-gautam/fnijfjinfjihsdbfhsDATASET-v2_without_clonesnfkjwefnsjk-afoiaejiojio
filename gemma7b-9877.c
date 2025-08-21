//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

#define WALL 1
#define EMPTY 0

int main()
{
    int **maze = NULL;
    int x, y;

    maze = malloc(MAZE_HEIGHT * sizeof(int *));
    for (y = 0; y < MAZE_HEIGHT; y++)
    {
        maze[y] = malloc(MAZE_WIDTH * sizeof(int));
        for (x = 0; x < MAZE_WIDTH; x++)
        {
            maze[y][x] = EMPTY;
        }
    }

    // Generate the maze
    generate_maze(maze);

    // Print the maze
    print_maze(maze);

    free(maze);

    return 0;
}

void generate_maze(int **maze)
{
    int x, y;

    // Randomly set walls
    for (y = 0; y < MAZE_HEIGHT; y++)
    {
        for (x = 0; x < MAZE_WIDTH; x++)
        {
            if (rand() % 2 == 0)
            {
                maze[y][x] = WALL;
            }
        }
    }
}

void print_maze(int **maze)
{
    int x, y;

    for (y = 0; y < MAZE_HEIGHT; y++)
    {
        for (x = 0; x < MAZE_WIDTH; x++)
        {
            printf("%d ", maze[y][x]);
        }
        printf("\n");
    }
}