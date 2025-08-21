//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define SIZE 9
#define BOX_SIZE 3

typedef struct
{
    int board[SIZE][SIZE];
    bool row_filled[SIZE][SIZE];
    bool col_filled[SIZE][SIZE];
    bool box_filled[BOX_SIZE][BOX_SIZE][SIZE];
} SudokuBoard;

/**
 * Initialize the SudokuBoard with empty values.
 */
static void InitializeBoard(SudokuBoard *board)
{
    memset(board, 0, sizeof(SudokuBoard));
}

/**
 * Print the SudokuBoard.
 */
static void PrintBoard(const SudokuBoard *board)
{
    for (int i = 0; i < SIZE; i++)
    {
        if (i % BOX_SIZE == 0)
        {
            printf("+-------+-------+-------+\n");
        }
        for (int j = 0; j < SIZE; j++)
        {
            if (j % BOX_SIZE == 0)
            {
                printf("| ");
            }
            printf("%d ", board->board[i][j]);
        }
        printf("|\n");
    }
    printf("+-------+-------+-------+\n");
}

/**
 * Check if a number can be placed in a cell.
 */
static bool CanPlace(const SudokuBoard *board, int row, int col, int number)
{
    return !board->row_filled[row][number - 1] &&
           !board->col_filled[col][number - 1] &&
           !board->box_filled[row / BOX_SIZE][col / BOX_SIZE][number - 1];
}

/**
 * Place a number in a cell.
 */
static void PlaceNumber(SudokuBoard *board, int row, int col, int number)
{
    board->board[row][col] = number;
    board->row_filled[row][number - 1] = true;
    board->col_filled[col][number - 1] = true;
    board->box_filled[row / BOX_SIZE][col / BOX_SIZE][number - 1] = true;
}

/**
 * Remove a number from a cell.
 */
static void RemoveNumber(SudokuBoard *board, int row, int col, int number)
{
    board->board[row][col] = 0;
    board->row_filled[row][number - 1] = false;
    board->col_filled[col][number - 1] = false;
    board->box_filled[row / BOX_SIZE][col / BOX_SIZE][number - 1] = false;
}

/**
 * Find an empty cell.
 * Return (-1, -1) if no empty cell is found.
 */
static void FindEmptyCell(const SudokuBoard *board, int *row, int *col)
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board->board[i][j] == 0)
            {
                *row = i;
                *col = j;
                return;
            }
        }
    }

    // No empty cell found
    *row = -1;
    *col = -1;
}

/**
 * Solve the Sudoku puzzle using backtracking.
 */
static bool SolveSudoku(SudokuBoard *board)
{
    int row, col;
    FindEmptyCell(board, &row, &col);

    if (row == -1 && col == -1)
    {
        return true; // Solved
    }

    for (int number = 1; number <= SIZE; number++)
    {
        if (CanPlace(board, row, col, number))
        {
            PlaceNumber(board, row, col, number);

            if (SolveSudoku(board))
            {
                return true;
            }

            RemoveNumber(board, row, col, number);
        }
    }

    return false; // Not solved
}

int main()
{
    SudokuBoard board;
    InitializeBoard(&board);

    // Set some initial values
    board.board[0][0] = 5;
    board.board[0][1] = 3;
    board.board[0][4] = 7;
    board.board[1][0] = 6;
    board.board[1][3] = 1;
    board.board[1][4] = 9;
    board.board[1][5] = 5;
    board.board[2][1] = 9;
    board.board[2][2] = 8;
    board.board[2][7] = 6;
    board.board[3][0] = 8;
    board.board[3][4] = 6;
    board.board[3][8] = 3;
    board.board[4][0] = 4;
    board.board[4][3] = 8;
    board.board[4][5] = 3;
    board.board[4][8] = 1;
    board.board[5][0] = 7;
    board.board[5][4] = 2;
    board.board[5][8] = 6;
    board.board[6][2] = 6;
    board.board[6][6] = 2;
    board.board[6][7] = 8;
    board.board[7][3] = 4;
    board.board[7][4] = 1;
    board.board[7][5] = 9;
    board.board[7][8] = 5;
    board.board[8][4] = 8;
    board.board[8][7] = 7;
    board.board[8][8] = 9;

    printf("Unsolved puzzle:\n");
    PrintBoard(&board);

    if (SolveSudoku(&board))
    {
        printf("\nSolved puzzle:\n");
        PrintBoard(&board);
    }
    else
    {
        printf("\nNo solution found.\n");
    }

    return 0;
}