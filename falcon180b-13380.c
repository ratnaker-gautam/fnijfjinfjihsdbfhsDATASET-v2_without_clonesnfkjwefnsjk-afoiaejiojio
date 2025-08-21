//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_VALUE 9
#define MAX_ROW 9
#define MAX_COL 9

int sudoku[SIZE][SIZE];
int solution[SIZE][SIZE];

int is_valid(int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (solution[row][i] == num || solution[i][col] == num) {
            return 0;
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (solution[(row / 3) * 3 + i][(col / 3) * 3 + j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void generate_solution() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (sudoku[i][j] == 0) {
                int num = rand() % MAX_VALUE + 1;
                while (!is_valid(i, j, num)) {
                    num = rand() % MAX_VALUE + 1;
                }
                solution[i][j] = num;
            } else {
                solution[i][j] = sudoku[i][j];
            }
        }
    }
}

void print_solution() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (i % 3 == 0 && j % 3 == 0) {
                sudoku[i][j] = 0;
            } else {
                sudoku[i][j] = rand() % MAX_VALUE + 1;
            }
        }
    }
    srand(time(NULL));
    generate_solution();
    print_solution();
    return 0;
}