//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

#define EMPTY 0
#define WALL 1
#define VISITED 2

int main()
{
    int **maze = NULL;
    int x, y;

    // Allocate memory for the maze
    maze = (int**)malloc(HEIGHT * sizeof(int*));
    for (y = 0; y < HEIGHT; y++)
    {
        maze[y] = (int*)malloc(WIDTH * sizeof(int));
    }

    // Initialize the maze
    for (y = 0; y < HEIGHT; y++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            maze[y][x] = EMPTY;
        }
    }

    // Generate the maze
    generate_maze(maze);

    // Print the maze
    for (y = 0; y < HEIGHT; y++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            printf("%d ", maze[y][x]);
        }
        printf("\n");
    }

    // Free the memory
    for (y = 0; y < HEIGHT; y++)
    {
        free(maze[y]);
    }
    free(maze);

    return 0;
}

void generate_maze(int **maze)
{
    int x, y;
    int seed = time(NULL);

    // Generate the seed
    srand(seed);

    // Recursively generate the maze
    for (y = 0; y < HEIGHT; y++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            if (rand() % 2 == 0)
            {
                maze[y][x] = WALL;
            }
        }
    }
}