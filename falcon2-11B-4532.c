//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: single-threaded
#include <stdio.h>
#include <stdbool.h>

// Helper function to check if a number can be placed in a specific position of the board
bool canPlace(int board[9][9], int x, int y, int num) {
    for (int i = 0; i < 9; i++) {
        if (board[x][i] == num || board[i][y] == num) {
            return false;
        }
    }
    int boxX = (x / 3) * 3;
    int boxY = (y / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[boxX + i][boxY + j] == num) {
                return false;
            }
        }
    }
    return true;
}

// Backtracking function to solve the Sudoku board
bool solve(int board[9][9], int x, int y, int num) {
    if (x == 9 && y == 9) {
        return true;
    }
    if (num == 0) {
        for (int i = 1; i <= 9; i++) {
            if (canPlace(board, x, y, i)) {
                num = i;
                if (solve(board, x + 1, y, 0)) {
                    return true;
                }
                num = 0;
            }
        }
        return false;
    }
    return solve(board, x + 1, y, 0);
}

int main() {
    int board[9][9] = { {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0} };

    solve(board, 0, 0, 1);

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}