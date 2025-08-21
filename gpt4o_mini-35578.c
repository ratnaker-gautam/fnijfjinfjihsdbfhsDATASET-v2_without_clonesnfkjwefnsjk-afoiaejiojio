//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: decentralized
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

void printBoard(int board[SIZE][SIZE]);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
bool findUnassignedLocation(int board[SIZE][SIZE], int *row, int *col);
bool usedInRow(int board[SIZE][SIZE], int row, int num);
bool usedInCol(int board[SIZE][SIZE], int col, int num);
bool usedInBox(int board[SIZE][SIZE], int boxStartRow, int boxStartCol, int num);

int main() {
    int board[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    printf("Sudoku Board:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSolved Sudoku Board:\n");
        printBoard(board);
    } else {
        printf("\nNo solution exists for the given Sudoku.\n");
    }

    return 0;
}

void printBoard(int board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++)
            printf("%d ", board[row][col]);
        printf("\n");
    }
}

bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    if (!findUnassignedLocation(board, &row, &col))
        return true; // Puzzle solved

    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num;

            if (solveSudoku(board))
                return true;
            board[row][col] = 0; // Backtrack
        }
    }
    return false; // Trigger backtracking
}

bool findUnassignedLocation(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0)
                return true;
        }
    }
    return false;
}

bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    return !usedInRow(board, row, num) &&
           !usedInCol(board, col, num) &&
           !usedInBox(board, row - row % 3, col - col % 3, num);
}

bool usedInRow(int board[SIZE][SIZE], int row, int num) {
    for (int col = 0; col < SIZE; col++)
        if (board[row][col] == num)
            return true;
    return false;
}

bool usedInCol(int board[SIZE][SIZE], int col, int num) {
    for (int row = 0; row < SIZE; row++)
        if (board[row][col] == num)
            return true;
    return false;
}

bool usedInBox(int board[SIZE][SIZE], int boxStartRow, int boxStartCol, int num) {
    for (int row = 0; row < 3; row++)
        for (int col = 0; col < 3; col++)
            if (board[row + boxStartRow][col + boxStartCol] == num)
                return true;
    return false;
}