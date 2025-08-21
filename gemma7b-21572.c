//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define WALL 1
#define EMPTY 0

int main()
{
    int **maze = NULL;
    int x, y;

    // Allocate memory for the maze
    maze = malloc(WIDTH * HEIGHT * sizeof(int));
    if (maze == NULL)
    {
        return -1;
    }

    // Initialize the maze
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            maze[x][y] = EMPTY;
        }
    }

    // Generate the maze
    generate_maze(maze, WIDTH, HEIGHT);

    // Print the maze
    print_maze(maze, WIDTH, HEIGHT);

    // Free the memory allocated for the maze
    free(maze);

    return 0;
}

void generate_maze(int **maze, int w, int h)
{
    int x, y;
    srand(time(NULL));

    // Generate the walls
    for (x = 0; x < w; x++)
    {
        for (y = 0; y < h; y++)
        {
            if (rand() % 5 == 0)
            {
                maze[x][y] = WALL;
            }
        }
    }

    // Create the passages
    for (x = 0; x < w; x++)
    {
        for (y = 0; y < h; y++)
        {
            if (maze[x][y] == EMPTY)
            {
                // Create a random number between 0 and 4
                int direction = rand() % 4;

                // Dig a passage in the chosen direction
                switch (direction)
                {
                    case 0:
                        maze[x][y - 1] = EMPTY;
                        break;
                    case 1:
                        maze[x + 1][y] = EMPTY;
                        break;
                    case 2:
                        maze[x][y + 1] = EMPTY;
                        break;
                    case 3:
                        maze[x - 1][y] = EMPTY;
                        break;
                }
            }
        }
    }
}

void print_maze(int **maze, int w, int h)
{
    int x, y;

    for (x = 0; x < w; x++)
    {
        for (y = 0; y < h; y++)
        {
            printf("%d ", maze[x][y]);
        }
        printf("\n");
    }
}