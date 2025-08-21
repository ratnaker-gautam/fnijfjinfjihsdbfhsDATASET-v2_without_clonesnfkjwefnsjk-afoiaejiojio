//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a number can be placed in a given cell
int isValid(int cell, int num, int board[9][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (board[i][j] == num || board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
void solve(int board[9][9]) {
    int i, j;
    // Iterate through each cell in the puzzle
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                for (int k = 1; k <= 9; k++) {
                    if (isValid(i, k, board)) {
                        board[i][j] = k;
                        solve(board);
                        board[i][j] = 0;
                    }
                }
            }
        }
    }
}

// Function to print the Sudoku puzzle
void print(int board[9][9]) {
    int i, j;
    printf(" ");
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
            if (j == 2 || j == 5) {
                printf(" | ");
            }
        }
        printf("\n");
        if (i == 2 || i == 5) {
            printf(" ---+---+---\n");
        }
    }
    printf(" ");
}

int main() {
    int board[9][9];
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }
    solve(board);
    print(board);
    return 0;
}