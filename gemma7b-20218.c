//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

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

    // Solve the Sudoku
    solveSudoku(board);

    // Print the solution
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void solveSudoku(int **board) {
    // Check if the Sudoku is solved
    if (isSudokuSolved(board)) {
        return;
    }

    // Iterate over the board
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            // If the cell is empty
            if (board[i][j] == 0) {
                // Iterate over the possible values for the cell
                for (int k = 1; k <= MAX; k++) {
                    // If the value is valid
                    if (isValid(board, i, j, k)) {
                        // Set the value of the cell
                        board[i][j] = k;

                        // Recursively solve the Sudoku
                        solveSudoku(board);

                        // If the Sudoku is solved, reset the value of the cell
                        board[i][j] = 0;
                    }
                }
            }
        }
    }
}

int isSudokuSolved(int **board) {
    // Check if the rows are solved
    for (int i = 0; i < MAX; i++) {
        int rowSum = 0;
        for (int j = 0; j < MAX; j++) {
            rowSum += board[i][j];
        }
        if (rowSum != MAX) {
            return 0;
        }
    }

    // Check if the columns are solved
    for (int j = 0; j < MAX; j++) {
        int columnSum = 0;
        for (int i = 0; i < MAX; i++) {
            columnSum += board[i][j];
        }
        if (columnSum != MAX) {
            return 0;
        }
    }

    // Check if the 3x3 blocks are solved
    for (int i = 0; i < MAX; i++) {
        int blockSum = 0;
        for (int j = 0; j < MAX; j++) {
            blockSum += board[i][j];
        }
        if (blockSum != MAX) {
            return 0;
        }
    }

    return 1;
}

int isValid(int **board, int i, int j, int k) {
    // Check if the value is valid for the row
    for (int l = 0; l < MAX; l++) {
        if (board[i][l] == k) {
            return 0;
        }
    }

    // Check if the value is valid for the column
    for (int m = 0; m < MAX; m++) {
        if (board[m][j] == k) {
            return 0;
        }
    }

    // Check if the value is valid for the block
    int blockI = i / 3;
    int blockJ = j / 3;
    for (int n = blockI * 3; n < blockI * 3 + 3; n++) {
        for (int o = blockJ * 3; o < blockJ * 3 + 3; o++) {
            if (board[n][o] == k) {
                return 0;
            }
        }
    }

    return 1;
}