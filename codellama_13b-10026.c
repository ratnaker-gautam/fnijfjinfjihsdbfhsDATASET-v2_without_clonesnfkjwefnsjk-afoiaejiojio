//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define N 9
#define SIZE (N * N)

typedef struct {
    int row;
    int col;
    int value;
} Cell;

typedef struct {
    Cell cells[SIZE];
    int size;
} Sudoku;

void printSudoku(Sudoku *sudoku) {
    int row, col;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            printf("%d ", sudoku->cells[row * N + col].value);
        }
        printf("\n");
    }
}

bool isValidRow(Sudoku *sudoku, int row, int value) {
    int col;
    for (col = 0; col < N; col++) {
        if (sudoku->cells[row * N + col].value == value) {
            return false;
        }
    }
    return true;
}

bool isValidCol(Sudoku *sudoku, int col, int value) {
    int row;
    for (row = 0; row < N; row++) {
        if (sudoku->cells[row * N + col].value == value) {
            return false;
        }
    }
    return true;
}

bool isValidSquare(Sudoku *sudoku, int row, int col, int value) {
    int r, c;
    for (r = row * N / 3; r < (row + 1) * N / 3; r++) {
        for (c = col * N / 3; c < (col + 1) * N / 3; c++) {
            if (sudoku->cells[r * N + c].value == value) {
                return false;
            }
        }
    }
    return true;
}

bool isValid(Sudoku *sudoku, int row, int col, int value) {
    return isValidRow(sudoku, row, value) && isValidCol(sudoku, col, value) && isValidSquare(sudoku, row, col, value);
}

void solveSudoku(Sudoku *sudoku) {
    int row, col;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (sudoku->cells[row * N + col].value == 0) {
                int value = 1;
                while (value <= N) {
                    if (isValid(sudoku, row, col, value)) {
                        sudoku->cells[row * N + col].value = value;
                        solveSudoku(sudoku);
                    }
                    value++;
                }
                sudoku->cells[row * N + col].value = 0;
                return;
            }
        }
    }
    printSudoku(sudoku);
}

int main() {
    Sudoku sudoku;
    sudoku.size = 0;
    int i;
    for (i = 0; i < SIZE; i++) {
        sudoku.cells[i].row = i / N;
        sudoku.cells[i].col = i % N;
        sudoku.cells[i].value = 0;
    }
    solveSudoku(&sudoku);
    return 0;
}