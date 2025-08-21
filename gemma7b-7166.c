//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 50

int main()
{
    int **maze = NULL;
    int width, height;
    int seed;

    // Allocate memory for the maze
    seed = time(NULL);
    width = rand() % MAX_WIDTH + 1;
    height = rand() % MAX_HEIGHT + 1;
    maze = malloc(height * sizeof(int *) + height);
    for (int i = 0; i < height; i++)
    {
        maze[i] = malloc(width * sizeof(int) + width);
    }

    // Generate the maze
    generate_maze(maze, width, height);

    // Print the maze
    print_maze(maze, width, height);

    // Free the memory
    for (int i = 0; i < height; i++)
    {
        free(maze[i]);
    }
    free(maze);

    return 0;
}

void generate_maze(int **maze, int width, int height)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            maze[y][x] = rand() % 2;
        }
    }
}

void print_maze(int **maze, int width, int height)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            printf("%d ", maze[y][x]);
        }
        printf("\n");
    }
}