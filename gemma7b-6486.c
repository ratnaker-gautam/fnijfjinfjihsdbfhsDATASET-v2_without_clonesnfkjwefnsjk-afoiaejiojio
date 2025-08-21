//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define EMPTY 0
#define WALL 1
#define VISITED 2

int main()
{
    int **maze = NULL;
    int x, y;

    // Allocate memory for the maze
    maze = (int**)malloc(HEIGHT * sizeof(int*));
    for (x = 0; x < HEIGHT; x++)
    {
        maze[x] = (int*)malloc(WIDTH * sizeof(int));
    }

    // Initialize the maze
    for (x = 0; x < HEIGHT; x++)
    {
        for (y = 0; y < WIDTH; y++)
        {
            maze[x][y] = EMPTY;
        }
    }

    // Generate the maze
    generate_maze(maze);

    // Print the maze
    for (x = 0; x < HEIGHT; x++)
    {
        for (y = 0; y < WIDTH; y++)
        {
            printf("%d ", maze[x][y]);
        }
        printf("\n");
    }

    // Free the memory
    for (x = 0; x < HEIGHT; x++)
    {
        free(maze[x]);
    }
    free(maze);

    return 0;
}

void generate_maze(int **maze)
{
    int x, y;
    int seed = time(NULL);

    // Seed the random number generator
    srand(seed);

    // Generate the walls
    for (x = 0; x < HEIGHT; x++)
    {
        for (y = 0; y < WIDTH; y++)
        {
            if (rand() % 2 == 0)
            {
                maze[x][y] = WALL;
            }
        }
    }

    // Mark the visited cells
    for (x = 0; x < HEIGHT; x++)
    {
        for (y = 0; y < WIDTH; y++)
        {
            if (maze[x][y] != WALL)
            {
                maze[x][y] = VISITED;
            }
        }
    }
}