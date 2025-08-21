//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_VALUE 9
#define MAX_ATTEMPTS 10
#define MAX_ITERATIONS 1000

void print_sudoku(int sudoku[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_valid_row(int sudoku[MAX_SIZE][MAX_SIZE], int row, int value) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (sudoku[row][i] == value) {
            return 0;
        }
    }
    return 1;
}

int is_valid_col(int sudoku[MAX_SIZE][MAX_SIZE], int col, int value) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (sudoku[i][col] == value) {
            return 0;
        }
    }
    return 1;
}

int is_valid_box(int sudoku[MAX_SIZE][MAX_SIZE], int row, int col, int value) {
    int i, j;
    int start_row = row - row % MAX_SIZE;
    int start_col = col - col % MAX_SIZE;
    for (i = start_row; i < start_row + MAX_SIZE; i++) {
        for (j = start_col; j < start_col + MAX_SIZE; j++) {
            if (sudoku[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

int is_valid_value(int sudoku[MAX_SIZE][MAX_SIZE], int row, int col, int value) {
    return is_valid_row(sudoku, row, value) && is_valid_col(sudoku, col, value) && is_valid_box(sudoku, row, col, value);
}

int solve_sudoku(int sudoku[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (sudoku[i][j] == 0) {
                int value = 1;
                while (!is_valid_value(sudoku, i, j, value)) {
                    value++;
                }
                sudoku[i][j] = value;
            }
        }
    }
    return 1;
}

int main() {
    int sudoku[MAX_SIZE][MAX_SIZE];
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            sudoku[i][j] = rand() % MAX_VALUE + 1;
        }
    }
    print_sudoku(sudoku);
    int solved = solve_sudoku(sudoku);
    if (solved) {
        print_sudoku(sudoku);
    } else {
        printf("Failed to solve Sudoku.\n");
    }
    return 0;
}