//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define TRUE 1
#define FALSE 0

int grid[SIZE][SIZE];
int checkRow[SIZE];
int checkCol[SIZE];
int checkBox[3][3];

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int isValid(int row, int col, int num) {
    for (int i = 0; i < row; i++) {
        if (grid[i][col] == num) {
            return FALSE;
        }
    }
    for (int i = 0; i < col; i++) {
        if (grid[row][i] == num) {
            return FALSE;
        }
    }
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (grid[i][j] == num) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

void solveSudoku() {
    initGrid();
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                int num = rand() % 9 + 1;
                while (!isValid(i, j, num)) {
                    num = rand() % 9 + 1;
                }
                grid[i][j] = num;
            }
        }
    }
    printGrid();
}

int main() {
    solveSudoku();
    return 0;
}