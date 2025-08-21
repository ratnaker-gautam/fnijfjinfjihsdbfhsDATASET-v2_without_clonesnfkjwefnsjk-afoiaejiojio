//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 9

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    srand(time(NULL));

    // Populate the board randomly
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = rand() % 9 + 1;
        }
    }

    // Solve the Sudoku
    sudoku_solver(board);

    // Print the solution
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

int sudoku_solver(int **board)
{
    // Check if the board is solved
    if (sudoku_is_solved(board))
    {
        return 1;
    }

    // Iterate over the board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            // If the cell is empty and the row, column, and 3x3 box are all free
            if (board[i][j] == 0 && sudoku_is_free(board, i, j))
            {
                // Assign a random number to the cell
                board[i][j] = rand() % 9 + 1;

                // Recursively solve the Sudoku
                if (sudoku_solver(board) == 1)
                {
                    return 1;
                }

                // Reset the cell to 0
                board[i][j] = 0;
            }
        }
    }

    // If no solution is found, return 0
    return 0;
}

int sudoku_is_solved(int **board)
{
    // Check if all cells are filled
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                return 0;
            }
        }
    }

    // Check if the rows are solved
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        int row_sum[9] = {0};
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            row_sum[board[i][j]]++;
        }

        for (int k = 0; k < 9; k++)
        {
            if (row_sum[k] != 1)
            {
                return 0;
            }
        }
    }

    // Check if the columns are solved
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        int column_sum[9] = {0};
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            column_sum[board[i][j]]++;
        }

        for (int k = 0; k < 9; k++)
        {
            if (column_sum[k] != 1)
            {
                return 0;
            }
        }
    }

    // Check if the 3x3 boxes are solved
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            int box_sum[9] = {0};
            int box_start_i = i / 3 * 3;
            int box_start_j = j / 3 * 3;

            for (int k = box_start_i; k < box_start_i + 3; k++)
            {
                for (int l = box_start_j; l < box_start_j + 3; l++)
                {
                    box_sum[board[k][l]]++;
                }
            }

            for (int m = 0; m < 9; m++)
            {
                if (box_sum[m] != 1)
                {
                    return 0;
                }
            }
        }
    }

    // If all conditions are met, return 1
    return 1;
}

int sudoku_is_free(int **board, int i, int j)
{
    // Check if the cell is already filled
    if (board[i][j] != 0)
    {
        return 0;
    }

    // Check if the row is free
    for (int k = 0; k < BOARD_SIZE; k++)
    {
        if (board[i][k] != 0)
        {
            return 0;
        }
    }

    // Check if the column is free
    for (int l = 0; l < BOARD_SIZE; l++)
    {
        if (board[l][j] != 0)
        {
            return 0;
        }
    }

    // Check if the box is free
    int box_start_i = i / 3 * 3;
    int box_start_j = j / 3 * 3;
    for (int k = box_start_i; k < box_start_i + 3; k++)
    {
        for (int l = box_start_j; l < box_start_j + 3; l++)
        {
            if (board[k][l] != 0)
            {
                return 0;
            }
        }
    }

    // If all conditions are met, return 1
    return 1;
}