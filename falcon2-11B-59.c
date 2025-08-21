//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Prototypes
void printBoard(int board[][9], int n);
int solve(int board[][9], int n);

int main() {
    int board[9][9];
    int n = 9;

    memset(board, 0, sizeof(board));
    memset(board[0], 1, 9);

    if (solve(board, n) == 1) {
        printBoard(board, n);
    } else {
        printf("No solution\n");
    }

    return 0;
}

// Prints the Sudoku board
void printBoard(int board[][9], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j]!= 0) {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Solves the Sudoku board
int solve(int board[][9], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == 0) {
                for (int k = 1; k <= 9; k++) {
                    if (isValid(board, i, j, k)) {
                        board[i][j] = k;

                        if (solve(board, n)) {
                            return 1;
                        }

                        board[i][j] = 0;
                    }
                }
            }
        }
    }

    return 0;
}

// Checks if a number is valid in a cell
int isValid(int board[][9], int i, int j, int n) {
    for (int k = 0; k < n; k++) {
        if (board[i][k] == n || board[k][j] == n || board[k][j] == n) {
            return 0;
        }
    }

    for (int k = 0; k < n; k++) {
        if (board[k][j] == n && k!= i) {
            return 0;
        }
    }

    if (board[i][j] == n) {
        return 0;
    }

    return 1;
}