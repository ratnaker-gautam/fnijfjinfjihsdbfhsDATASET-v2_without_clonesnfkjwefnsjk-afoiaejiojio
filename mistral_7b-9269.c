//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 9

typedef struct {
    int grid[N][N];
    int row;
    int col;
} Sudoku;

bool is_valid(Sudoku *sudoku, int num, int row, int col) {
    for (int i = 0; i < N; ++i) {
        if (sudoku->grid[row][i] == num) {
            return false;
        }
        if (sudoku->grid[i][col] == num) {
            return false;
        }
    }
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (int i = box_row; i < box_row + 3; ++i) {
        for (int j = box_col; j < box_col + 3; ++j) {
            if (sudoku->grid[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solve_sudoku(Sudoku *sudoku) {
    int row = sudoku->row;
    int col = sudoku->col;
    if (row >= N && col < N) {
        sudoku->col = 0;
        row++;
    }

    if (col >= N) {
        return row < N && solve_sudoku(sudoku);
    }

    if (sudoku->grid[row][col] != 0) {
        sudoku->col++;
        return solve_sudoku(sudoku);
    }

    for (int num = 1; num <= N; ++num) {
        if (is_valid(sudoku, num, row, col)) {
            sudoku->grid[row][col] = num;
            sudoku->col++;
            if (sudoku->col < N) {
                return solve_sudoku(sudoku);
            }
            sudoku->grid[row][col] = 0;
            sudoku->col = col;
        }
    }
    return false;
}

void print_sudoku(Sudoku *sudoku) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            printf("%d%c", sudoku->grid[i][j], j < N - 1 ? ' ' : '\n');
        }
    }
}

void generate_random_sudoku(Sudoku *sudoku) {
    srand(time(NULL));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            sudoku->grid[i][j] = rand() % (N + 1);
            if (sudoku->grid[i][j] > 0) {
                int row = i / 3 * 3 + j / 3;
                int col = j / 3;
                while (is_valid(sudoku, sudoku->grid[i][j], i, j)) {
                    sudoku->grid[i][j]++;
                }
                sudoku->grid[i][j]--;
                int temp = sudoku->grid[row][col];
                sudoku->grid[row][col] = sudoku->grid[i][j];
                sudoku->grid[i][j] = temp;
            }
        }
    }
}

int main() {
    Sudoku sudoku;
    memset(&sudoku, 0, sizeof(Sudoku));
    generate_random_sudoku(&sudoku);
    printf("Random Sudoku:\n");
    print_sudoku(&sudoku);

    if (solve_sudoku(&sudoku)) {
        printf("Solved Sudoku:\n");
        print_sudoku(&sudoku);
    } else {
        printf("Unable to solve this Sudoku.\n");
    }

    return 0;
}