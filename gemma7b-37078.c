//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

int main()
{
    int **board = (int **)malloc(MAX * MAX * sizeof(int));
    for (int i = 0; i < MAX; i++)
    {
        board[i] = (int *)malloc(MAX * sizeof(int));
        for (int j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Generate the Sudoku puzzle
    generate_sudoku(board);

    // Solve the sudoku puzzle
    solve_sudoku(board);

    // Print the solved sudoku puzzle
    print_sudoku(board);

    // Free the memory allocated for the board
    for (int i = 0; i < MAX; i++)
    {
        free(board[i]);
    }
    free(board);

    return 0;
}

void generate_sudoku(int **board)
{
    // Randomly fill the board with numbers between 1 and 9
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

void solve_sudoku(int **board)
{
    // Iterate over the board to find an empty cell
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                // Check if the number is valid
                if (valid(board, i, j, board[i][j]))
                {
                    // Set the number in the cell
                    board[i][j] = board[i][j];

                    // Recursively solve the sudoku puzzle
                    solve_sudoku(board);

                    // If the puzzle is solved, return
                    if (check_sudoku(board))
                    {
                        return;
                    }

                    // If the puzzle is not solved, reset the number in the cell
                    board[i][j] = 0;
                }
            }
        }
    }

    // If the puzzle is not solved, return
    return;
}

void print_sudoku(int **board)
{
    // Print the Sudoku puzzle
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int valid(int **board, int i, int j, int num)
{
    // Check if the number is valid for the row
    for (int k = 0; k < MAX; k++)
    {
        if (board[i][k] == num)
        {
            return 0;
        }
    }

    // Check if the number is valid for the column
    for (int l = 0; l < MAX; l++)
    {
        if (board[l][j] == num)
        {
            return 0;
        }
    }

    // Check if the number is valid for the 3x3 box
    int x = i / 3;
    int y = j / 3;
    for (int r = x * 3; r < x * 3 + 3; r++)
    {
        for (int c = y * 3; c < y * 3 + 3; c++)
        {
            if (board[r][c] == num)
            {
                return 0;
            }
        }
    }

    // The number is valid
    return 1;
}

int check_sudoku(int **board)
{
    // Check if all cells are filled
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                return 0;
            }
        }
    }

    // The puzzle is solved
    return 1;
}