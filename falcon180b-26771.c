//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SIZE 9
#define MAX_VALUE 9
#define MAX_TRIES 1000

void print_sudoku(int sudoku[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%2d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int sudoku[MAX_SIZE][MAX_SIZE], int i, int j, int value) {
    int k;
    for (k = 0; k < MAX_SIZE; k++) {
        if (sudoku[i][k] == value || sudoku[k][j] == value) {
            return 0;
        }
    }
    int x = (i / 3) * 3;
    int y = (j / 3) * 3;
    for (k = x; k < x + 3; k++) {
        for (int l = y; l < y + 3; l++) {
            if (sudoku[k][l] == value) {
                return 0;
            }
        }
    }
    return 1;
}

int solve_sudoku(int sudoku[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (sudoku[i][j] == 0) {
                int value = 1;
                while (!is_valid(sudoku, i, j, value)) {
                    value++;
                }
                sudoku[i][j] = value;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int sudoku[MAX_SIZE][MAX_SIZE];
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            sudoku[i][j] = rand() % MAX_VALUE + 1;
        }
    }
    print_sudoku(sudoku);
    solve_sudoku(sudoku);
    print_sudoku(sudoku);
    return 0;
}