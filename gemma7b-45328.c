//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 20

#define EMPTY 0
#define WALL 1
#define PATH 2

int main()
{
    int **maze = NULL;
    int x, y;
    int seed = time(NULL);
    int i, j;

    // Allocate memory for the maze
    maze = (int**)malloc(MAZE_SIZE * sizeof(int*));
    for(x = 0; x < MAZE_SIZE; x++)
    {
        maze[x] = (int*)malloc(MAZE_SIZE * sizeof(int));
    }

    // Generate the maze
    generate_maze(maze, seed);

    // Print the maze
    for(x = 0; x < MAZE_SIZE; x++)
    {
        for(y = 0; y < MAZE_SIZE; y++)
        {
            printf("%d ", maze[x][y]);
        }
        printf("\n");
    }

    // Free the memory
    for(x = 0; x < MAZE_SIZE; x++)
    {
        free(maze[x]);
    }
    free(maze);

    return 0;
}

void generate_maze(int **maze, int seed)
{
    int x, y;
    srand(seed);

    // Create the walls of the maze
    for(x = 0; x < MAZE_SIZE; x++)
    {
        for(y = 0; y < MAZE_SIZE; y++)
        {
            maze[x][y] = WALL;
        }
    }

    // Create the path of the maze
    for(x = 0; x < MAZE_SIZE; x++)
    {
        for(y = 0; y < MAZE_SIZE; y++)
        {
            if(rand() % 2 == 0)
            {
                maze[x][y] = PATH;
            }
        }
    }
}