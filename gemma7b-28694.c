//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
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

    int solve(int **board) {
        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                if (board[i][j] == 0) {
                    for (int k = 0; k < MAX; k++) {
                        if (board[k][j] != 0 && k != i) {
                            int n = board[k][j];
                            board[i][j] = n;
                            if (solve(board)) {
                                return 1;
                            } else {
                                board[i][j] = 0;
                            }
                        }
                    }
                    return 0;
                }
            }
        }
        return 1;
    }

    if (solve(board)) {
        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found");
    }

    return 0;
}