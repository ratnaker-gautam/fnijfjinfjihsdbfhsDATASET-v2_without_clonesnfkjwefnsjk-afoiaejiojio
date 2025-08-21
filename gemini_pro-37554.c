//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct cell {
    int x, y;
    int walls[4];  // 0-up, 1-right, 2-down, 3-left
} cell;

int stack[WIDTH * HEIGHT];
int top = 0;
int maze[HEIGHT][WIDTH];

void visit(int x, int y)
{
    maze[y][x] = 1;
    stack[top++] = x + y * WIDTH;
}

int main()
{
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = 0;

    visit(0, 0);

    while (top > 0)
    {
        int index = stack[--top];
        int x = index % WIDTH;
        int y = index / WIDTH;

        int directions[4];
        int num_directions = 0;

        if (y > 0 && maze[y - 1][x] == 0) directions[num_directions++] = 0;
        if (x + 1 < WIDTH && maze[y][x + 1] == 0) directions[num_directions++] = 1;
        if (y + 1 < HEIGHT && maze[y + 1][x] == 0) directions[num_directions++] = 2;
        if (x > 0 && maze[y][x - 1] == 0) directions[num_directions++] = 3;

        if (num_directions > 0)
        {
            int direction = directions[rand() % num_directions];
            switch (direction)
            {
                case 0: maze[y - 1][x] = 1; visit(x, y - 1); break;
                case 1: maze[y][x + 1] = 1; visit(x + 1, y); break;
                case 2: maze[y + 1][x] = 1; visit(x, y + 1); break;
                case 3: maze[y][x - 1] = 1; visit(x - 1, y); break;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c", maze[i][j] ? '#' : ' ');
        }
        printf("\n");
    }

    return 0;
}