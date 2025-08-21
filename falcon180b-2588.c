//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_TRIES 1000000

int board[SIZE][SIZE];
int solution[SIZE][SIZE];
int tries = 0;

int valid_row(int row, int num)
{
    for (int i = 0; i < SIZE; i++)
    {
        if (solution[row][i] == num)
        {
            return 0;
        }
    }
    return 1;
}

int valid_col(int col, int num)
{
    for (int i = 0; i < SIZE; i++)
    {
        if (solution[i][col] == num)
        {
            return 0;
        }
    }
    return 1;
}

int valid_box(int row, int col, int num)
{
    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = box_row; i < box_row + 3; i++)
    {
        for (int j = box_col; j < box_col + 3; j++)
        {
            if (solution[i][j] == num)
            {
                return 0;
            }
        }
    }
    return 1;
}

int solve_sudoku(int row, int col)
{
    if (row == SIZE)
    {
        row = 0;
        col++;
    }
    if (col == SIZE)
    {
        return 1;
    }

    if (board[row][col]!= 0)
    {
        return solve_sudoku(row, col + 1);
    }

    for (int num = 1; num <= SIZE; num++)
    {
        if (valid_row(row, num) && valid_col(col, num) && valid_box(row, col, num))
        {
            board[row][col] = num;
            if (solve_sudoku(row, col + 1))
            {
                return 1;
            }
            board[row][col] = 0;
        }
    }
    return 0;
}

int main()
{
    srand(time(NULL));

    int i, j;
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            board[i][j] = rand() % SIZE + 1;
        }
    }

    solve_sudoku(0, 0);

    printf("Solution: \n");
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }

    return 0;
}