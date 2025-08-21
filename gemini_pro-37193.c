//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9
#define NR 3
#define NC 3

int solved;
int board[N][N];
int grid[NR][NC][N];

int isSafe(int row, int col, int num) {
    int i, j;

    for (i = 0; i < N; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    for (i = 0; i < N; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    int r = row / NR;
    int c = col / NC;
    for (i = r * NR; i < r * NR + NR; i++) {
        for (j = c * NC; j < c * NC + NC; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

void printBoard() {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void solveSudoku() {
    int row, col, num;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0) {
                for (num = 1; num <= N; num++) {
                    if (isSafe(row, col, num)) {
                        board[row][col] = num;
                        solveSudoku();
                        if (solved) {
                            return;
                        }
                        else {
                            board[row][col] = 0;
                        }
                    }
                }
                return;
            }
        }
    }

    solved = 1;
}

void preprocess() {
    int i, j, k, r, c;

    for (i = 0; i < NR; i++) {
        for (j = 0; j < NC; j++) {
            for (k = 0; k < N; k++) {
                grid[i][j][k] = 0;
            }
        }
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] != 0) {
                r = i / NR;
                c = j / NC;
                grid[r][c][board[i][j] - 1] = 1;
            }
        }
    }
}

void updateGrid(int row, int col, int num) {
    int r = row / NR;
    int c = col / NC;

    grid[r][c][num - 1] = 1;
}

int isUnique(int row, int col) {
    int i, j;
    int count = 0;

    for (i = 0; i < N; i++) {
        if (board[row][i] == 0) {
            for (j = 0; j < N; j++) {
                if (grid[row / NR][col / NC][j] == 0) {
                    count++;
                }
            }
        }
    }

    if (count == 1) {
        return 1;
    }
    else {
        return 0;
    }
}

void findUnique() {
    int row, col, i, j;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0) {
                if (isUnique(row, col)) {
                    for (i = 0; i < N; i++) {
                        if (grid[row / NR][col / NC][i] == 0) {
                            board[row][col] = i + 1;
                            updateGrid(row, col, i + 1);
                            break;
                        }
                    }
                }
            }
        }
    }
}

void solveSudokuOptimized() {
    preprocess();

    while (!solved) {
        solveSudoku();
        findUnique();
    }
}

int main() {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }

    board[0][0] = 5;
    board[0][1] = 3;
    board[0][4] = 7;
    board[1][0] = 6;
    board[1][3] = 1;
    board[1][4] = 9;
    board[1][5] = 5;
    board[2][1] = 9;
    board[2][2] = 8;
    board[2][7] = 6;
    board[3][0] = 8;
    board[3][4] = 6;
    board[3][8] = 3;
    board[4][0] = 4;
    board[4][3] = 8;
    board[4][5] = 3;
    board[4][8] = 1;
    board[5][0] = 7;
    board[5][4] = 2;
    board[5][8] = 6;
    board[6][1] = 6;
    board[6][6] = 2;
    board[6][7] = 8;
    board[7][3] = 4;
    board[7][4] = 1;
    board[7][5] = 9;
    board[7][8] = 5;
    board[8][4] = 8;
    board[8][7] = 7;
    board[8][8] = 9;

    printf("Unsolved Sudoku:\n");
    printBoard();

    solveSudokuOptimized();

    printf("\nSolved Sudoku:\n");
    printBoard();

    return 0;
}