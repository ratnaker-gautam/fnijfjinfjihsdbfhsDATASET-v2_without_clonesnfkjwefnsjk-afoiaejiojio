//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_ROWS 9
#define MAX_COLS 9
#define MAX_NUMBERS 9

int main() {
    srand(time(NULL));

    int sudoku[MAX_SIZE][MAX_SIZE];
    int rows[MAX_ROWS][MAX_SIZE];
    int cols[MAX_COLS][MAX_SIZE];

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            sudoku[i][j] = rand() % 9 + 1;
            rows[i][j] = sudoku[i][j];
            cols[j][i] = sudoku[i][j];
        }
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    int count = 0;
    while (count < MAX_NUMBERS) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;

        if (sudoku[row][col] == 0) {
            int num = rand() % 9 + 1;

            if (count == 0) {
                sudoku[row][col] = num;
            } else {
                if (isValid(sudoku, row, col, num)) {
                    sudoku[row][col] = num;
                }
            }

            count++;
        }
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}

int isValid(int sudoku[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        if (sudoku[row][i] == num) {
            return 0;
        }
    }

    for (i = 0; i < MAX_SIZE; i++) {
        if (sudoku[i][col] == num) {
            return 0;
        }
    }

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (i!= row && j!= col && sudoku[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}