//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9
#define SIZE (N * N)

typedef struct {
    int grid[SIZE];
    int row[N][N];
    int col[N][N];
    int sub[N][N];
} Sudoku;

int isValid(Sudoku *sudoku) {
    for (int i = 0; i < SIZE; i++) {
        if (sudoku->grid[i] != 0) {
            int row = i / N;
            int col = i % N;
            int sub = (row / 3) * 3 + (col / 3);
            if (sudoku->row[row][sudoku->grid[i]] != 0 || sudoku->col[col][sudoku->grid[i]] != 0 || sudoku->sub[sub][sudoku->grid[i]] != 0) {
                return 0;
            }
        }
    }
    return 1;
}

void printGrid(Sudoku *sudoku) {
    for (int i = 0; i < SIZE; i++) {
        if (i % N == 0) {
            printf("\n");
        }
        printf("%d ", sudoku->grid[i]);
    }
    printf("\n");
}

void solve(Sudoku *sudoku) {
    if (isValid(sudoku)) {
        printGrid(sudoku);
        return;
    }
    for (int i = 0; i < SIZE; i++) {
        if (sudoku->grid[i] == 0) {
            for (int j = 1; j <= N; j++) {
                sudoku->grid[i] = j;
                solve(sudoku);
                sudoku->grid[i] = 0;
            }
            return;
        }
    }
}

int main() {
    Sudoku sudoku;
    memset(sudoku.grid, 0, SIZE * sizeof(int));
    sudoku.grid[0] = 5;
    sudoku.grid[1] = 3;
    sudoku.grid[2] = 0;
    sudoku.grid[3] = 0;
    sudoku.grid[4] = 7;
    sudoku.grid[5] = 0;
    sudoku.grid[6] = 0;
    sudoku.grid[7] = 0;
    sudoku.grid[8] = 0;
    sudoku.grid[9] = 0;
    solve(&sudoku);
    return 0;
}