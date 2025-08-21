//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION 200

int board[HEIGHT][WIDTH];
int next_board[HEIGHT][WIDTH];

void init_board()
{
    int i, j;

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board()
{
    int i, j;

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            if (board[i][j] == 1)
            {
                printf("*");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y)
{
    int count = 0;
    int i, j;

    for (i = -1; i <= 1; i++)
    {
        for (j = -1; j <= 1; j++)
        {
            if ((i!= 0 || j!= 0) && board[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH] == 1)
            {
                count++;
            }
        }
    }

    next_board[y][x] = (count == 2 || count == 3)? 1 : 0;
}

void next_generation()
{
    int i, j;

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            count_neighbors(i, j);
        }
    }

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            board[i][j] = next_board[i][j];
        }
    }
}

int main()
{
    srand(time(NULL));
    init_board();

    while (1)
    {
        system("clear");
        print_board();
        next_generation();
        usleep(100000);
    }

    return 0;
}