//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9
#define MAX_VALUE 9

int sudoku[ROWS][COLS];

void init_sudoku() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            sudoku[i][j] = 0;
        }
    }
}

void print_sudoku() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int row, int col, int value) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        if(sudoku[i][col] == value) {
            return 0;
        }
    }
    for(j = 0; j < COLS; j++) {
        if(sudoku[row][j] == value) {
            return 0;
        }
    }
    int start_row = (row / 3) * 3;
    int start_col = (col / 3) * 3;
    for(i = start_row; i < start_row + 3; i++) {
        for(j = start_col; j < start_col + 3; j++) {
            if(sudoku[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

void solve_sudoku() {
    int i, j, value;
    srand(time(NULL));
    init_sudoku();
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            do {
                value = rand() % MAX_VALUE + 1;
            } while(!is_valid(i, j, value));
            sudoku[i][j] = value;
        }
    }
    print_sudoku();
}

int main() {
    solve_sudoku();
    return 0;
}