//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
/*
 * A unique C Sudoku solver example program in a Sherlock Holmes style
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9
#define N2 81

void print_sudoku(int *sudoku) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", sudoku[i * N + j]);
            if (j == N - 1) {
                printf("\n");
            }
        }
    }
}

int is_valid(int *sudoku, int i, int j, int n) {
    for (int k = 0; k < N; k++) {
        if (sudoku[i * N + k] == n && k != j) {
            return 0;
        }
    }
    for (int k = 0; k < N; k++) {
        if (sudoku[k * N + j] == n && k != i) {
            return 0;
        }
    }
    return 1;
}

void solve(int *sudoku) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sudoku[i * N + j] == 0) {
                for (int n = 1; n <= N; n++) {
                    if (is_valid(sudoku, i, j, n)) {
                        sudoku[i * N + j] = n;
                        solve(sudoku);
                        sudoku[i * N + j] = 0;
                    }
                }
                return;
            }
        }
    }
    print_sudoku(sudoku);
}

int main() {
    int sudoku[N2];
    for (int i = 0; i < N2; i++) {
        sudoku[i] = 0;
    }
    solve(sudoku);
    return 0;
}