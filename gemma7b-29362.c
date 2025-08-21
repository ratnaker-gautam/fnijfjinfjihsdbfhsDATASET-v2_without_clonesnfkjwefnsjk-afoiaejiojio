//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

int main() {
    int board[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int i, j, k;

    // Generate a random Sudoku board
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            board[i][j] = rand() % MAX + 1;
        }
    }

    // Solve the Sudoku board
    solveSudoku(board);

    // Print the solved Sudoku board
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void solveSudoku(int **board) {
    int i, j, k;

    // Check if the board is solved
    if (isSolved(board)) {
        return;
    }

    // Iterate over the board
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            // If the cell is empty and the row and column are not full
            if (board[i][j] == 0 && isRowFull(board, i) && isColumnFull(board, j)) {
                // Iterate over the possible values for the cell
                for (k = 1; k <= MAX; k++) {
                    // If the value is not already used in the cell
                    if (board[i][j] == k) {
                        // Set the value of the cell
                        board[i][j] = k;

                        // Recursively solve the Sudoku board
                        solveSudoku(board);

                        // If the board is solved, return
                        if (isSolved(board)) {
                            return;
                        }

                        // Reset the value of the cell
                        board[i][j] = 0;
                    }
                }
            }
        }
    }

    // If no solution is found, return
    return;
}

int isSolved(int **board) {
    int i, j;

    // Check if the rows are solved
    for (i = 0; i < MAX; i++) {
        if (!isRowFull(board, i)) {
            return 0;
        }
    }

    // Check if the columns are solved
    for (j = 0; j < MAX; j++) {
        if (!isColumnFull(board, j)) {
            return 0;
        }
    }

    // Check if the 3x3 blocks are solved
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (!isBlockFull(board, i, j)) {
                return 0;
            }
        }
    }

    // If all conditions are met, return 1
    return 1;
}

int isRowFull(int **board, int row) {
    int i;

    for (i = 0; i < MAX; i++) {
        if (board[row][i] == 0) {
            return 0;
        }
    }

    return 1;
}

int isColumnFull(int **board, int column) {
    int i;

    for (i = 0; i < MAX; i++) {
        if (board[i][column] == 0) {
            return 0;
        }
    }

    return 1;
}

int isBlockFull(int **board, int blockRow, int blockColumn) {
    int i, j;

    for (i = blockRow; i < blockRow + 3; i++) {
        for (j = blockColumn; j < blockColumn + 3; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }

    return 1;
}