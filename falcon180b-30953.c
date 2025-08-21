//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 25
#define WALL '#'
#define PATH''

char maze[HEIGHT][WIDTH];

void create_maze(int x, int y)
{
    int dir = rand() % 4;
    int nx = x + (dir == 0? -1 : dir == 1? 1 : 0);
    int ny = y + (dir == 2? -1 : dir == 3? 1 : 0);

    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == WALL)
    {
        maze[y][x] |= (1 << dir);
        create_maze(nx, ny);
    }
}

void generate_maze()
{
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            maze[i][j] = WALL;
        }
    }

    create_maze(0, 0);
}

void print_maze()
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    generate_maze();
    print_maze();

    return 0;
}