//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

typedef struct Cell
{
    int x, y;
    char state;
} Cell;

Cell cells[WIDTH][HEIGHT];

void initialize()
{
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            cells[x][y].x = x;
            cells[x][y].y = y;
            cells[x][y].state = ' ';
        }
    }
}

void draw()
{
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            printf("%c ", cells[x][y].state);
        }
        printf("\n");
    }
}

int main()
{
    initialize();

    // Place the paddle
    cells[2][0].state = 'P';

    // Place the ball
    cells[1][1].state = 'B';

    draw();

    // Game loop
    while (1)
    {
        int direction = rand() % 4;

        switch (direction)
        {
            case LEFT:
                cells[1][1].x--;
                break;
            case RIGHT:
                cells[1][1].x++;
                break;
            case UP:
                cells[1][1].y--;
                break;
            case DOWN:
                cells[1][1].y++;
                break;
        }

        draw();

        if (cells[1][1].x == 0 || cells[1][1].x == WIDTH - 1)
        {
            direction = (direction + 1) % 4;
        }

        if (cells[1][1].y == 0 || cells[1][1].y == HEIGHT - 1)
        {
            direction = (direction + 1) % 4;
        }
    }

    return 0;
}