//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SIZE 9
#define TRUE 1
#define FALSE 0

void print_sudoku(int sudoku[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int sudoku[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        if (sudoku[row][i] == num)
            return false;
    }
    for (i = 0; i < MAX_SIZE; i++) {
        if (sudoku[i][col] == num)
            return false;
    }
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (sudoku[i][j] == num)
                return false;
        }
    }
    return true;
}

void solve_sudoku(int sudoku[MAX_SIZE][MAX_SIZE]) {
    int i, j, count = 0;
    while (count < 100) {
        int row, col;
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                if (sudoku[i][j] == 0) {
                    row = i;
                    col = j;
                    break;
                }
            }
        }
        if (row == -1 && col == -1)
            break;
        int num = 1;
        while (!is_valid(sudoku, row, col, num)) {
            num++;
        }
        sudoku[row][col] = num;
        count++;
    }
    print_sudoku(sudoku);
}

int main() {
    int sudoku[MAX_SIZE][MAX_SIZE];
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            sudoku[i][j] = rand() % 2;
        }
    }
    solve_sudoku(sudoku);
    return 0;
}