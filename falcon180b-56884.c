//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50
#define POPULATION 300

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void initialize_board()
{
    srand(time(NULL));

    for (int i = 0; i < ROWS; ++i)
    {
        for (int j = 0; j < COLS; ++j)
        {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board()
{
    for (int i = 0; i < ROWS; ++i)
    {
        for (int j = 0; j < COLS; ++j)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y)
{
    int count = 0;

    for (int i = -1; i <= 1; ++i)
    {
        for (int j = -1; j <= 1; ++j)
        {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;

            count += board[nx][ny];
        }
    }

    return count;
}

void next_generation()
{
    for (int i = 0; i < ROWS; ++i)
    {
        for (int j = 0; j < COLS; ++j)
        {
            int neighbors = count_neighbors(i, j);

            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3))
            {
                next_board[i][j] = 0;
            }
            else if (board[i][j] == 0 && neighbors == 3)
            {
                next_board[i][j] = 1;
            }
            else
            {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

int main()
{
    initialize_board();
    print_board();

    for (int generation = 0; generation < 100; ++generation)
    {
        next_generation();
        print_board();
    }

    return 0;
}