//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct
{
    int width;
    int height;
    int **maze;
} maze_t;

maze_t* create_maze(int width, int height)
{
    maze_t* maze = (maze_t*)malloc(sizeof(maze_t));
    if (maze == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    maze->width = width;
    maze->height = height;
    maze->maze = (int**)malloc(height * sizeof(int*));
    if (maze->maze == NULL)
    {
        printf("Memory allocation failed!\n");
        free(maze);
        return NULL;
    }
    for (int i = 0; i < height; i++)
    {
        maze->maze[i] = (int*)malloc(width * sizeof(int));
        if (maze->maze[i] == NULL)
        {
            printf("Memory allocation failed!\n");
            for (int j = 0; j < i; j++)
            {
                free(maze->maze[j]);
            }
            free(maze->maze);
            free(maze);
            return NULL;
        }
    }
    return maze;
}

void destroy_maze(maze_t* maze)
{
    for (int i = 0; i < maze->height; i++)
    {
        free(maze->maze[i]);
    }
    free(maze->maze);
    free(maze);
}

void print_maze(maze_t* maze)
{
    for (int i = 0; i < maze->height; i++)
    {
        for (int j = 0; j < maze->width; j++)
        {
            printf("%d ", maze->maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void generate_maze(maze_t* maze)
{
    int i, j;
    srand(time(NULL));
    for (i = 0; i < maze->height; i++)
    {
        for (j = 0; j < maze->width; j++)
        {
            maze->maze[i][j] = rand() % 2;
        }
    }
}

int main()
{
    int width = 20;
    int height = 20;
    maze_t* maze = create_maze(width, height);
    if (maze == NULL)
    {
        printf("Failed to create maze!\n");
        return 1;
    }
    generate_maze(maze);
    print_maze(maze);
    destroy_maze(maze);
    return 0;
}