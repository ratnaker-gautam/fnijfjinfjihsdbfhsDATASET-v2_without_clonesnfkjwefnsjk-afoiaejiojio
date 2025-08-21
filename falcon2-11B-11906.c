//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include<stdio.h>
#include<stdlib.h>

#define INF 99999999

void printSudoku(int sudoku[9][9], int n, int m) {
    int i, j;
    for(i = 0; i < n; i++) {
        for(j = 0; j < m; j++) {
            if(sudoku[i][j]!= 0) {
                printf("%d ", sudoku[i][j]);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int solveSudoku(int sudoku[9][9], int n, int m) {
    int row, col, i, j;
    int val;

    for(i = 0; i < n; i++) {
        for(j = 0; j < m; j++) {
            if(sudoku[i][j] == 0) {
                for(val = 1; val <= 9; val++) {
                    if(valid(i, j, val, sudoku, n, m)) {
                        sudoku[i][j] = val;
                        if(solveSudoku(sudoku, n, m)) {
                            return 1;
                        }
                        sudoku[i][j] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int valid(int row, int col, int val, int sudoku[9][9], int n, int m) {
    int i, j;
    for(i = 0; i < n; i++) {
        if(sudoku[i][col] == val) {
            return 0;
        }
    }
    for(i = 0; i < m; i++) {
        if(sudoku[row][i] == val) {
            return 0;
        }
    }
    int box_x = (row / 3) * 3;
    int box_y = (col / 3) * 3;
    for(i = box_x; i < box_x + 3; i++) {
        for(j = box_y; j < box_y + 3; j++) {
            if(sudoku[i][j] == val) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int sudoku[9][9] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 } };
    int n = 9;
    int m = 9;
    if(solveSudoku(sudoku, n, m)) {
        printf("Sudoku is solved!\n");
    } else {
        printf("No solution!\n");
    }
    return 0;
}