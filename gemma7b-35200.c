//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: unmistakable
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

#define WALL_CHAR '#'
#define EMPTY_CHAR '.'

void generate_maze(int **maze, int w, int h)
{
    int x, y;

    // Allocate memory for the maze
    maze = malloc(w * h * sizeof(int));
    if (maze == NULL)
    {
        return;
    }

    // Initialize the maze with empty cells
    for (x = 0; x < w; x++)
    {
        for (y = 0; y < h; y++)
        {
            maze[x][y] = EMPTY_CHAR;
        }
    }

    // Create the walls
    generate_walls(maze, w, h);

    // Randomly open some passages
    open_passages(maze, w, h);
}

void generate_walls(int **maze, int w, int h)
{
    int x, y;

    // Randomly choose walls
    for (x = 0; x < w; x++)
    {
        for (y = 0; y < h; y++)
        {
            if (rand() % 2 == 0)
            {
                maze[x][y] = WALL_CHAR;
            }
        }
    }
}

void open_passages(int **maze, int w, int h)
{
    int x, y;

    // Open a few passages
    for (x = 0; x < w; x++)
    {
        for (y = 0; y < h; y++)
        {
            if (rand() % 5 == 0)
            {
                maze[x][y] = EMPTY_CHAR;
            }
        }
    }
}

int main()
{
    int **maze;
    int w, h;

    // Generate the maze
    generate_maze(&maze, MAZE_WIDTH, MAZE_HEIGHT);

    // Print the maze
    for (w = 0; w < MAZE_WIDTH; w++)
    {
        for (h = 0; h < MAZE_HEIGHT; h++)
        {
            printf("%c ", maze[w][h]);
        }
        printf("\n");
    }

    return 0;
}