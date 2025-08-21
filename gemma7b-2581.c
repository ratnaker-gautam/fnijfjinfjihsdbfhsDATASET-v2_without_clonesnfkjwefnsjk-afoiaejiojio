//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

typedef struct Cell
{
    int x, y;
    char state;
} Cell;

Cell cells[WIDTH * HEIGHT];

void init_board()
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        cells[i].x = -1;
        cells[i].y = -1;
        cells[i].state = ' ';
    }
}

void draw_board()
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        switch (cells[i].state)
        {
            case ' ':
                printf(" ");
                break;
            case 'o':
                printf("o");
                break;
            case 'O':
                printf("O");
                break;
            case '#':
                printf("#");
                break;
        }
    }
    printf("\n");
}

void place_ball()
{
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    while (cells[x * HEIGHT + y].state != ' ')
    {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    }
    cells[x * HEIGHT + y].state = 'o';
}

int main()
{
    init_board();
    place_ball();
    draw_board();

    return 0;
}