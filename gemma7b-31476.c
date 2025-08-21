//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int main()
{
    // Allocate memory for the maze
    int **maze = (int **)malloc(MAZE_HEIGHT * sizeof(int *));
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        maze[i] = (int *)malloc(MAZE_WIDTH * sizeof(int));
    }

    // Generate the maze
    generate_maze(maze);

    // Print the maze
    print_maze(maze);

    // Free the memory
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        free(maze[i]);
    }
    free(maze);

    return 0;
}

void generate_maze(int **maze)
{
    // Set the walls of the maze
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        for (int j = 0; j < MAZE_WIDTH; j++)
        {
            if (i == 0 || j == 0 || i == MAZE_HEIGHT - 1 || j == MAZE_WIDTH - 1)
            {
                maze[i][j] = 1;
            }
            else
            {
                maze[i][j] = 0;
            }
        }
    }

    // Dig the passages
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        for (int j = 0; j < MAZE_WIDTH; j++)
        {
            if (maze[i][j] == 0)
            {
                // Randomly choose a direction
                int direction = rand() % 4;

                // Dig a passage in the chosen direction
                switch (direction)
                {
                    case 0:
                        maze[i - 1][j] = 0;
                        break;
                    case 1:
                        maze[i][j + 1] = 0;
                        break;
                    case 2:
                        maze[i + 1][j] = 0;
                        break;
                    case 3:
                        maze[i][j - 1] = 0;
                        break;
                }
            }
        }
    }
}

void print_maze(int **maze)
{
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        for (int j = 0; j < MAZE_WIDTH; j++)
        {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}