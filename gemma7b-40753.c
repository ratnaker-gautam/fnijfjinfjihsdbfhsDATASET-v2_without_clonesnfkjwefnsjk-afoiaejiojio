//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: unmistakable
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

    int i, j, k, l, num, attempts = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Generate the Sudoku puzzle
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }

    // Solve the sudoku puzzle
    while (!solveSudoku(board)) {
        attempts++;
    }

    // Print the solution
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Print the number of attempts
    printf("Number of attempts: %d\n", attempts);

    return 0;
}

int solveSudoku(int **board) {
    int i, j, k, l, num, found = 0;

    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (board[i][j] == 0) {
                for (k = 0; k < MAX; k++) {
                    for (l = 0; l < MAX; l++) {
                        if (board[k][l] != 0 && k != i && l != j) {
                            num = board[k][l];
                            if (num == board[i][j] && !isSafe(board, i, j, num)) {
                                board[i][j] = num;
                                found = 1;
                            }
                        }
                    }
                }
            }
        }
    }

    return found;
}

int isSafe(int **board, int i, int j, int num) {
    int k, l, found = 0;

    // Check the row
    for (k = 0; k < MAX; k++) {
        if (board[k][j] == num) {
            found = 1;
        }
    }

    // Check the column
    for (l = 0; l < MAX; l++) {
        if (board[i][l] == num) {
            found = 1;
        }
    }

    // Check the 3x3 box
    int boxI = i / 3;
    int boxJ = j / 3;
    for (k = boxI * 3; k < boxI * 3 + 3; k++) {
        for (l = boxJ * 3; l < boxJ * 3 + 3; l++) {
            if (board[k][l] == num) {
                found = 1;
            }
        }
    }

    return !found;
}