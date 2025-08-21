//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define BOX_SIZE 3
#define EMPTY '.'

void print_sudoku(char sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", sudoku[i][j]);
        }
        printf("\n");
    }
}

void generate_sudoku(char sudoku[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            sudoku[i][j] = rand() % 2? EMPTY : (rand() % 9) + 1;
        }
    }
}

int is_valid(char sudoku[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (sudoku[row][i] == num)
            return 0;
    }
    for (i = 0; i < SIZE; i++) {
        if (sudoku[i][col] == num)
            return 0;
    }
    int box_row = row - row % BOX_SIZE;
    int box_col = col - col % BOX_SIZE;
    for (i = box_row; i < box_row + BOX_SIZE; i++) {
        for (j = box_col; j < box_col + BOX_SIZE; j++) {
            if (sudoku[i][j] == num)
                return 0;
        }
    }
    return 1;
}

void solve_sudoku(char sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (sudoku[i][j] == EMPTY) {
                int num = 1;
                while (!is_valid(sudoku, i, j, num)) {
                    num++;
                }
                sudoku[i][j] = num;
            }
        }
    }
}

int main() {
    char sudoku[SIZE][SIZE];
    generate_sudoku(sudoku);
    printf("Original Sudoku:\n");
    print_sudoku(sudoku);
    solve_sudoku(sudoku);
    printf("\nSolved Sudoku:\n");
    print_sudoku(sudoku);
    return 0;
}