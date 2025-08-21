//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

#define WALL 1
#define EMPTY 0

int main()
{
    int **maze = NULL;
    int seed = time(NULL);

    // Allocate memory for the maze
    maze = malloc(MAZE_HEIGHT * sizeof(int *));
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        maze[i] = malloc(MAZE_WIDTH * sizeof(int));
    }

    // Generate the maze
    generate_maze(maze, MAZE_WIDTH, MAZE_HEIGHT, seed);

    // Draw the maze
    draw_maze(maze, MAZE_WIDTH, MAZE_HEIGHT);

    // Free the memory
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        free(maze[i]);
    }
    free(maze);

    return 0;
}

void generate_maze(int **maze, int width, int height, int seed)
{
    srand(seed);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            maze[y][x] = EMPTY;
        }
    }

    // Create a random number of walls
    int num_walls = rand() % (width * height);

    // Place the walls
    for (int i = 0; i < num_walls; i++)
    {
        int x = rand() % width;
        int y = rand() % height;

        maze[y][x] = WALL;
    }
}

void draw_maze(int **maze, int width, int height)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (maze[y][x] == WALL)
            {
                printf("%c", '#');
            }
            else
            {
                printf("%c", '.');
            }
        }

        printf("\n");
    }
}