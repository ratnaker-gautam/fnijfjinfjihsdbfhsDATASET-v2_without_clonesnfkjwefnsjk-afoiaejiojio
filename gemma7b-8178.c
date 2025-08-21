//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

#define WALL 1
#define EMPTY 0

int main()
{
    int x, y, seed, maze[MAZE_WIDTH][MAZE_HEIGHT];

    // Seed the random number generator
    seed = time(NULL);
    srand(seed);

    // Create the maze
    for (x = 0; x < MAZE_WIDTH; x++)
    {
        for (y = 0; y < MAZE_HEIGHT; y++)
        {
            maze[x][y] = EMPTY;
        }
    }

    // Dig the tunnels
    for (x = 0; x < MAZE_WIDTH; x++)
    {
        for (y = 0; y < MAZE_HEIGHT; y++)
        {
            if (rand() % 2 == 0)
            {
                maze[x][y] = WALL;
            }
        }
    }

    // Print the maze
    for (x = 0; x < MAZE_WIDTH; x++)
    {
        for (y = 0; y < MAZE_HEIGHT; y++)
        {
            printf("%c ", maze[x][y] == WALL ? '#' : '.');
        }
        printf("\n");
    }

    return 0;
}