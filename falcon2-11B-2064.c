//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

void generate_maze(int maze[HEIGHT][WIDTH]);
void print_maze(int maze[HEIGHT][WIDTH]);

int main()
{
    int maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}

void generate_maze(int maze[HEIGHT][WIDTH])
{
    int row, col, i, j;
    srand(time(NULL));

    for (row = 0; row < HEIGHT; row++)
    {
        for (col = 0; col < WIDTH; col++)
        {
            maze[row][col] = 0;
        }
    }

    for (i = 0; i < HEIGHT - 1; i++)
    {
        for (j = 0; j < WIDTH - 1; j++)
        {
            if (maze[i][j] == 0)
            {
                maze[i][j] = 1;
                maze[i+1][j] = 1;
                maze[i][j+1] = 1;
                maze[i+1][j+1] = 1;
            }
        }
    }

    for (row = 0; row < HEIGHT - 1; row++)
    {
        for (col = 0; col < WIDTH - 1; col++)
        {
            if (maze[row][col] == 0)
            {
                maze[row][col] = 1;
                maze[row+1][col] = 1;
                maze[row][col+1] = 1;
                maze[row+1][col+1] = 1;
            }
        }
    }
}

void print_maze(int maze[HEIGHT][WIDTH])
{
    int i, j;

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            if (maze[i][j] == 1)
            {
                printf("1");
            }
            else
            {
                printf("0");
            }
        }
        printf("\n");
    }
}