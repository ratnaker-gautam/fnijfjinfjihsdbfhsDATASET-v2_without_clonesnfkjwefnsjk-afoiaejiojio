//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 60

void init_board(int board[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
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

int count_neighbors(int board[ROWS][COLS], int x, int y)
{
    int count = 0;
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            if ((i!= 0 || j!= 0) && board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == 1)
            {
                count++;
            }
        }
    }
    return count;
}

void next_generation(int board[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == 1)
            {
                if (neighbors < 2)
                {
                    board[i][j] = 0;
                }
            }
            else
            {
                if (neighbors == 3)
                {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main()
{
    srand(time(NULL));
    int board[ROWS][COLS];
    init_board(board);
    print_board(board);

    for (int i = 0; i < 10; i++)
    {
        next_generation(board);
        print_board(board);
        usleep(100000);
    }

    return 0;
}