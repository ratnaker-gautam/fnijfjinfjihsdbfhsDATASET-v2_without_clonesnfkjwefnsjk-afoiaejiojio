//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_VALUE 9

typedef struct {
    int row;
    int col;
    int value;
} Cell;

typedef struct {
    int value;
    int count;
} Value;

void print_sudoku(int puzzle[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int puzzle[SIZE][SIZE], int row, int col, int value) {
    int i, j;
    for (i = 0; i < SIZE; ++i) {
        if (puzzle[row][i] == value)
            return 0;
    }
    for (i = 0; i < SIZE; ++i) {
        if (puzzle[i][col] == value)
            return 0;
    }
    for (i = row - row % 3; i < row + row % 3; ++i) {
        for (j = col - col % 3; j < col + col % 3; ++j) {
            if (puzzle[i][j] == value)
                return 0;
        }
    }
    return 1;
}

int solve_sudoku(int puzzle[SIZE][SIZE]) {
    int i, j, k;
    Cell empty_cell;
    empty_cell.row = -1;
    empty_cell.col = -1;
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            if (puzzle[i][j] == 0) {
                empty_cell.row = i;
                empty_cell.col = j;
                break;
            }
        }
        if (empty_cell.row!= -1)
            break;
    }
    if (empty_cell.row == -1)
        return 1;
    for (k = 1; k <= MAX_VALUE; ++k) {
        if (is_valid(puzzle, empty_cell.row, empty_cell.col, k)) {
            puzzle[empty_cell.row][empty_cell.col] = k;
            if (solve_sudoku(puzzle))
                return 1;
            puzzle[empty_cell.row][empty_cell.col] = 0;
        }
    }
    return 0;
}

int main() {
    int puzzle[SIZE][SIZE];
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            puzzle[i][j] = rand() % MAX_VALUE;
        }
    }
    solve_sudoku(puzzle);
    print_sudoku(puzzle);
    return 0;
}