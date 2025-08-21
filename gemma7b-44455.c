//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 50
#define MAZE_HEIGHT 50

#define WALL 1
#define EMPTY 0

int main()
{
    int **maze = NULL;
    int x, y;

    // Allocate memory for the maze
    maze = (int**)malloc(MAZE_HEIGHT * sizeof(int*));
    for(x = 0; x < MAZE_HEIGHT; x++)
    {
        maze[x] = (int*)malloc(MAZE_WIDTH * sizeof(int));
    }

    // Generate the maze
    generate_maze(maze);

    // Print the maze
    print_maze(maze);

    // Free the memory
    for(x = 0; x < MAZE_HEIGHT; x++)
    {
        free(maze[x]);
    }
    free(maze);

    return 0;
}

void generate_maze(int **maze)
{
    int x, y, i, j;

    // Randomly set walls
    for(x = 0; x < MAZE_HEIGHT; x++)
    {
        for(y = 0; y < MAZE_WIDTH; y++)
        {
            maze[x][y] = EMPTY;
            if(rand() % 5 == 0)
            {
                maze[x][y] = WALL;
            }
        }
    }

    // Create a connected path
    for(i = 0; i < MAZE_HEIGHT; i++)
    {
        for(j = 0; j < MAZE_WIDTH; j++)
        {
            if(maze[i][j] == EMPTY)
            {
                // Connect to a random neighbor
                if(rand() % 2 == 0)
                {
                    maze[i][j] = EMPTY;
                }
            }
        }
    }
}

void print_maze(int **maze)
{
    int x, y;

    for(x = 0; x < MAZE_HEIGHT; x++)
    {
        for(y = 0; y < MAZE_WIDTH; y++)
        {
            printf("%d ", maze[x][y]);
        }
        printf("\n");
    }
}